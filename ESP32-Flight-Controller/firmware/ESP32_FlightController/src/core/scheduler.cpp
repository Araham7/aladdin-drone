// =====================================================================
//  Scheduler: hardware init + FreeRTOS tasks
//    Core 1: flightTask (prio 24, 500 Hz)  -> sirf flight
//    Core 0: rxTask 20, gpsTask 15, mspTask 10, housekeepingTask 5, BT/WiFi stack
// =====================================================================
#include "scheduler.h"
#include <Arduino.h>
#include <esp_system.h>
#include "../config.h"
#include "../version.h"
#include "types.h"
#include "state.h"
#include "timing.h"
#include "../settings/settings.h"
#include "../hal/hal_i2c.h"
#include "../hal/hal_spi.h"
#include "../drivers/imu_dev.h"
#include "../drivers/buzzer.h"
#include "../drivers/led.h"
#include "../sensors/mag.h"
#include "../sensors/baro.h"
#include "../sensors/battery.h"
#include "../rx/rx_nrf24.h"
#include "../nav/gps.h"
#include "../comms/msp.h"
#include "../comms/msp_frame.h"
#include "../comms/link_usb.h"
#include "../comms/link_bt.h"
#include "../comms/link_wifi.h"
#include "../flight/flight_loop.h"
#include "../flight/mixer.h"

#if CONFIG_FREERTOS_HZ != 1000
#error "FreeRTOS tick 1000 Hz chahiye (ESP32 Arduino default)"
#endif
#if (1000 % LOOP_HZ) != 0
#error "LOOP_HZ 1000 ko poora divide kare (500 ya 1000)"
#endif

static QueueHandle_t s_cmdQ = nullptr;
static bool s_cfgLoaded = false;
static bool s_imuOk = false, s_rxOk = false;

bool fcCommandSend(const FcCommand& c) {
  return s_cmdQ && xQueueSend(s_cmdQ, &c, 0) == pdTRUE;
}
bool fcCommandReceive(FcCommand& c) {
  return s_cmdQ && xQueueReceive(s_cmdQ, &c, 0) == pdTRUE;
}

// ---------------- Core 1: flight ----------------
static void flightTask(void*) {
  const TickType_t period = pdMS_TO_TICKS(1000 / LOOP_HZ);
  TickType_t last = xTaskGetTickCount();
  uint32_t prev = micros();
  for (;;) {
    vTaskDelayUntil(&last, period);
    uint32_t now = micros();
    uint32_t cyc = now - prev;
    prev = now;
    float dt = fconstrain(cyc * 1e-6f, 0.0005f, 0.01f);
    timingRecord(cyc, now / 1000);
    flightStep(dt, now);
    timingRecordWork(micros() - now);
    g_flightLoopCount = g_flightLoopCount + 1;
  }
}

// ---------------- Core 0: remote ----------------
static void rxTask(void*) {
  for (;;) {
    rxPoll(millis());
    vTaskDelay(1);
  }
}

// ---------------- Core 0: GPS ----------------
static void gpsTask(void*) {
  for (;;) {
    gpsPoll(millis());
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

// ---------------- Core 0: app (MSP over USB / BT / WiFi) ----------------
typedef int  (*LinkRead)(uint8_t*, int);
typedef void (*LinkWrite)(const uint8_t*, size_t);
struct Link { LinkRead rd; LinkWrite wr; MspParser parser; };

static void mspTask(void*) {
  static Link links[3];
  links[0].rd = linkUsbRead;  links[0].wr = linkUsbWrite;
  links[1].rd = linkBtRead;   links[1].wr = linkBtWrite;
  links[2].rd = linkWifiRead; links[2].wr = linkWifiWrite;
  static MspReply reply;
  uint8_t buf[64];
  for (;;) {
    for (int l = 0; l < 3; l++) {
#if !FC_DEBUG
      const bool usbAllowed = true;
#else
      const bool usbAllowed = false;          // debug text USB par hai
#endif
      if (l == 0 && !usbAllowed) continue;
      int n = links[l].rd(buf, sizeof(buf));
      for (int i = 0; i < n; i++) {
        if (mspParse(links[l].parser, buf[i])) {
          mspHandle(links[l].parser.cmd, links[l].parser.payload, links[l].parser.size, reply);
          links[l].wr(reply.buf, reply.len);
        }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(2));
  }
}

// ---------------- Core 0: battery, buzzer, LED, save, watchdog ----------------
static void housekeepingTask(void*) {
  uint32_t lastCount = 0, lastChange = millis();
  uint32_t lastPrint = 0;
  const uint32_t bootMs = millis();
  for (;;) {
    uint32_t now = millis();
    batteryUpdate(now);

    Snapshot s;
    snapshotGet(s);
    bool armed = (s.state == FcState::ARMED || s.state == FcState::FAILSAFE);

    // Alarm priority: failsafe > battery critical > low > beeper
    BatState bs = batteryState();
    Alarm al = Alarm::NONE;
    if (s.state == FcState::FAILSAFE) al = Alarm::FAILSAFE;
    else if (bs == BatState::CRITICAL) al = Alarm::BAT_CRIT;
    else if (bs == BatState::WARN) al = Alarm::BAT_LOW;
    else if (s.boxActive & (1u << BOXBEEPER)) al = Alarm::BEEPER;
    buzzerSetAlarm(al);

    LedMode lm = LedMode::DISARMED;
    if (!s_imuOk) lm = LedMode::ERROR;
    else if (s.state == FcState::CALIBRATING || s.state == FcState::BOOT) lm = LedMode::CALIBRATING;
    else if (s.state == FcState::ARMED) lm = LedMode::ARMED;
    else if (s.state == FcState::FAILSAFE) lm = LedMode::FAILSAFE;
    ledSet(lm);

    // Settings save: sirf disarmed, sirf yahan (flash write CPU ko rok sakta hai)
    if (settingsSaveIfRequested(!armed)) buzzerPlay(Beep::SAVED);

    // Software watchdog (sirf armed): flight loop 200 ms tak ruka -> motor band + restart.
    // Disarmed me flash save ke time CPU thoda rukta hai, tab motor waise bhi band hain.
    if (g_flightLoopCount != lastCount) { lastCount = g_flightLoopCount; lastChange = now; }
    else if (armed && now - bootMs > 3000 && now - lastChange > 200) {
      motorsEmergencyStop();
      esp_restart();
    }

    buzzerUpdate(now);
    ledUpdate(now);

#if FC_DEBUG
    if (now - lastPrint >= 500) {
      lastPrint = now;
      RxStats rs = rxStats();
      Serial.printf("[%s] R%6.1f P%6.1f H%6.1f | thr %4u arm %4u | M %4u %4u %4u %4u | "
                    "cyc %u/%u us work %d | LQ %u | bat %.2fV | blk 0x%03X\n",
                    stateName(s.state), s.angle[0], s.angle[1], s.heading, s.rc[THROTTLE], s.rc[AUX1_CH],
                    s.motor[0], s.motor[1], s.motor[2], s.motor[3], s.cycleUs, s.cycleMaxUs, s.debug[1],
                    rs.linkQuality, batteryCentiVolt() / 100.0f, s.armBlock);
    }
#else
    (void)lastPrint;
#endif
    vTaskDelay(pdMS_TO_TICKS(20));            // 50 Hz
  }
}

void schedulerStart() {
  // 1) SABSE PEHLE motors = 1000 us (boot par ESC jhatka na de)
  motorsInit();
  buzzerInit();
  ledInit();
  Serial.begin(USB_BAUD);
  delay(50);

  // 2) Settings + sensors
  s_cfgLoaded = settingsLoad();
  batteryInit();
  i2cInit();                 // compass (GPS module) + baro
  s_imuOk = imuDevInit();    // IMU_TYPE se: ICM-20948 (SPI) ya MPU6050 (I2C)
  magInit();
  baroInit();

  // 3) Radio, GPS, app links
  halSpiInit();
  s_rxOk = rxInit();
  gpsInit();
  linkUsbInit();
  linkBtInit();
  linkWifiInit();

#if FC_DEBUG
  Serial.printf("\n%s v%s | IMU %s %s (0x%02X) | nRF24 %s | MAG %s | BARO %s | settings %s\n",
                FC_NAME, FC_VERSION_STR, IMU_NAME, s_imuOk ? "OK" : "NOT FOUND", imuDevWhoAmI(),
                s_rxOk ? "OK" : "NOT FOUND", magAvailable() ? "OK" : "-", baroAvailable() ? "OK" : "-",
                s_cfgLoaded ? "loaded" : "DEFAULTS");
#endif

  // 4) Flight state + tasks
  flightInit(s_imuOk);
  s_cmdQ = xQueueCreate(8, sizeof(FcCommand));
  buzzerPlay(s_cfgLoaded ? Beep::BOOT : Beep::DEFAULTS);

  xTaskCreatePinnedToCore(flightTask,       "flight", 6144, nullptr, 24, nullptr, 1);
  xTaskCreatePinnedToCore(rxTask,           "rx",     4096, nullptr, 20, nullptr, 0);
#if USE_GPS
  xTaskCreatePinnedToCore(gpsTask,          "gps",    4096, nullptr, 15, nullptr, 0);
#else
  (void)gpsTask;
#endif
  xTaskCreatePinnedToCore(mspTask,          "msp",    6144, nullptr, 10, nullptr, 0);
  xTaskCreatePinnedToCore(housekeepingTask, "house",  4096, nullptr,  5, nullptr, 0);
}
