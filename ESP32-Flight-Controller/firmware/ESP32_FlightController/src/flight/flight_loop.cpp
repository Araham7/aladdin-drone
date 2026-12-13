// =====================================================================
//  Flight loop: ye function har 2 ms Core 1 par chalta hai.
//  Isme kabhi delay(), Serial.print, flash write, malloc nahi.
// =====================================================================
#include "flight_loop.h"
#include <Arduino.h>
#include <string.h>
#include "../config.h"
#include "../core/types.h"
#include "../core/state.h"
#include "../core/scheduler.h"
#include "../core/timing.h"
#include "../settings/settings.h"
#include "../drivers/imu_dev.h"
#include "../drivers/buzzer.h"
#include "../hal/hal_i2c.h"
#include "../sensors/sensor_align.h"
#include "../sensors/gyro.h"
#include "../sensors/acc.h"
#include "../sensors/mag.h"
#include "../sensors/baro.h"
#include "../sensors/battery.h"
#include "../rx/rx.h"
#include "../rx/rx_nrf24.h"
#include "../rx/rc_commands.h"
#include "../nav/gps.h"
#include "../nav/poshold.h"
#include "../nav/rth.h"
#include "imu.h"
#include "pid.h"
#include "mixer.h"
#include "modes.h"
#include "althold.h"
#include "arming.h"
#include "failsafe.h"
#include "tuning.h"

static FcState  s_state = FcState::BOOT;
static FsPhase  s_fsPhase = FsPhase::NONE;
static bool     s_imuOk = false;
static bool     s_switchWasOff = false;
static bool     s_prevArmBox = false;
static uint16_t s_armBlock = 0;
static PidAxis  s_pid[3];
static bool     s_saturated = false;
static Failsafe s_fs;
static CrashDetector s_crash;
static Tuning   s_tune;
static AltHold  s_alt;
static PosHold  s_pos;
static Rth      s_rth;
static float    s_hoverThr = 1400;
static bool     s_wasThrottleLow = true;
static uint16_t s_motorTest[4] = {MINCOMMAND, MINCOMMAND, MINCOMMAND, MINCOMMAND};
static uint32_t s_motorTestMs = 0;
static uint8_t  s_escCal = 0;          // 0 off, 1 HIGH, 2 LOW
static uint32_t s_loop = 0;
static uint32_t s_lastBoxes = 0;
static uint16_t s_motor[4] = {MINCOMMAND, MINCOMMAND, MINCOMMAND, MINCOMMAND};
static uint16_t s_imuFailLoops = 0;

static void resetFlightState() {
  for (int i = 0; i < 3; i++) pidReset(s_pid[i]);
  s_crash = CrashDetector();
  s_fs = Failsafe();
  s_alt.active = false;
  s_pos.active = false;
  s_rth.phase = RthPhase::IDLE;
  s_fsPhase = FsPhase::NONE;
  s_saturated = false;
}

static void doArm() {
  resetFlightState();
  s_state = FcState::ARMED;
  s_motorTestMs = 0;
  s_escCal = 0;
  if (baroAvailable()) baroSetGround();
  g_settings.armCount++;
  if (navSetHome()) buzzerPlay(Beep::HOME_SET);
  else buzzerPlay(Beep::ARM);
}

static void doDisarm() {
  s_state = FcState::DISARMED;
  resetFlightState();
  buzzerPlay(Beep::DISARM);
}

static void handleCommand(const FcCommand& c, uint32_t nowMs) {
  bool canDo = (s_state == FcState::DISARMED) && !s_prevArmBox;
  switch (c.type) {
    case CmdType::ACC_CAL:  if (canDo && s_imuOk) accStartCalibration(); break;
    case CmdType::MAG_CAL:  if (canDo && magAvailable()) magStartCalibration(nowMs); break;
    case CmdType::GYRO_CAL:
      if (canDo && s_imuOk) { gyroStartCalibration(); s_state = FcState::CALIBRATING; }
      break;
    case CmdType::MOTOR_TEST:
      if (canDo && !s_escCal) {
        for (int i = 0; i < 4; i++)
          s_motorTest[i] = (uint16_t)iconstrain(c.v[i], MINCOMMAND, MOTOR_TEST_MAX);
        s_motorTestMs = nowMs ? nowMs : 1;
      }
      break;
    case CmdType::ESC_CAL:
      if (canDo) { s_escCal = (uint8_t)(c.v[0] <= 2 ? c.v[0] : 0); s_motorTestMs = 0; }
      break;
  }
}

void flightInit(bool imuOk) {
  s_imuOk = imuOk;
  imuReset();
  s_hoverThr = g_settings.failsafeThrottle;
  if (imuOk) { gyroInit(); s_state = FcState::CALIBRATING; }
  else s_state = FcState::DISARMED;        // arm block: NO_IMU
}

void flightStep(float dt, uint32_t nowUs) {
  const uint32_t nowMs = nowUs / 1000;
  Settings& S = g_settings;
  s_loop++;

  // ---------------- 1. Sensors (IMU bus + I2C ka maalik sirf ye task) ----------------
  int16_t ra[3], rg[3], a[3], g[3];
  bool imuReadOk = false;
  if (s_imuOk && imuDevRead(ra, rg)) {
    alignApply(IMU_ALIGN, ra, a);
    alignApply(IMU_ALIGN, rg, g);
    gyroUpdate(g, dt);
    accUpdate(a);
    imuReadOk = true;
  }
  // IMU lagatar fail (taar dheela / bus atka): purane data par PID chalana khatarnak
  if (imuReadOk) s_imuFailLoops = 0;
  else if (s_imuFailLoops < 60000) s_imuFailLoops++;
  const bool imuHealthy = s_imuOk && s_imuFailLoops < (LOOP_HZ / 5);     // 200 ms
  const uint32_t slot = s_loop % 10;                 // 50 Hz slots
  if (slot == 0 && magAvailable())  magRead(nowMs);
  if (slot == 5 && baroAvailable()) baroRead(dt * 10.0f);
  if (gyroTakeRetryEvent()) buzzerPlay(Beep::GYRO_RETRY);
  if (accTakeDoneEvent() || magTakeDoneEvent()) buzzerPlay(Beep::CAL_DONE);

  // ---------------- 2. Attitude ----------------
  if (gyroIsCalibrated() && !gyroCalibrating())
    imuUpdate(gyroRateDps(), accG(), magValid() ? magVec() : nullptr, S.magDeclination / 10.0f, dt);
  const ImuOut att = imuGet();
  const float* gyro = gyroRateDps();

  // ---------------- 3. Commands (app se) ----------------
  FcCommand cmd;
  for (int n = 0; n < 4 && fcCommandReceive(cmd); n++) handleCommand(cmd, nowMs);

  // ---------------- 4. Remote ----------------
  uint16_t rc[RC_CHANS];
  bool rxLost, rxEver;
  rxGet(rc, rxLost, rxEver);
  uint32_t boxes = rxLost ? s_lastBoxes : modesCompute(rc, S.activate);
  s_lastBoxes = boxes;
  const bool armBox = !rxLost && boxOn(boxes, BOXARM);
  if (!rxLost && !armBox) s_switchWasOff = true;

  // Motor test: 1 s me naya command nahi = band. ARM switch ON = band
  bool motorTest = s_motorTestMs && (nowMs - s_motorTestMs) < 1000;
  if (armBox) { s_motorTestMs = 0; s_escCal = 0; motorTest = false; }

  // ---------------- 5. Disarmed-only kaam ----------------
  if (s_state == FcState::DISARMED && !rxLost) {
    StickCmd sc = rcStickCommand(rc, nowMs);
    if (sc == StickCmd::GYRO_CAL && s_imuOk) { gyroStartCalibration(); s_state = FcState::CALIBRATING; }
    else if (sc == StickCmd::ACC_CAL && s_imuOk) accStartCalibration();
  }
  TuneEvent te = tuningUpdate(s_tune, rc, s_state == FcState::DISARMED && !rxLost, S, nowMs);
  switch (te) {
    case TuneEvent::ENTER: buzzerPlay(Beep::TUNE_ENTER); break;
    case TuneEvent::UP:    buzzerPlay(Beep::TUNE_UP);    break;
    case TuneEvent::DOWN:  buzzerPlay(Beep::TUNE_DOWN);  break;
    case TuneEvent::EXIT:  buzzerPlay(Beep::TUNE_EXIT);  break;
    default: break;
  }

  // ---------------- 6. GPS data (v3) ----------------
  NavData nav;
  memset(&nav, 0, sizeof(nav));
  bool navOn = navGet(nav);
  bool canNav = USE_GPS && navOn && navFixGood(nav) && magValid() && baroAvailable();

  // ---------------- 7. State machine ----------------
  bool rthDone = false;
  switch (s_state) {
    case FcState::BOOT:
      s_state = FcState::CALIBRATING;
      break;

    case FcState::CALIBRATING:
      if (gyroIsCalibrated() && !gyroCalibrating()) { s_state = FcState::DISARMED; buzzerPlay(Beep::GYRO_OK); }
      break;

    case FcState::DISARMED: {
      ArmInputs in;
      in.switchWasOff      = s_switchWasOff;
      in.throttleRc        = rc[THROTTLE];
      in.roll              = att.roll;
      in.pitch             = att.pitch;
      in.imuOk             = imuHealthy;
      in.gyroCalibrated    = gyroIsCalibrated() && !gyroCalibrating();
      in.accCalibrated     = S.accCalibrated != 0;
      in.rxFailsafe        = rxLost;
      in.batteryCritical   = batteryState() == BatState::CRITICAL;
      in.motorTestOrEscCal = motorTest || s_escCal;
      in.cycleMaxUs        = timingCycleMaxUs();
      in.sensorCalibrating = accCalibrating() || magCalibrating();
      in.tuning            = s_tune.active;
      s_armBlock = armingCheck(in);
      if (armBox && !s_prevArmBox) {               // sirf switch ON karne ke pal
        if (s_armBlock == 0) doArm();
        else buzzerPlay(Beep::ARM_FAIL);
      }
      break;
    }

    case FcState::ARMED:
      s_armBlock = 0;
      if (rxLost) {
        s_state = FcState::FAILSAFE;
      } else if (!armBox) {
        doDisarm();
      } else if (crashCheck(s_crash, att.roll, att.pitch, nowMs) || !imuHealthy) {
        doDisarm();
      }
      break;

    case FcState::FAILSAFE: break;   // neeche handle
  }

  if (s_state == FcState::FAILSAFE) {
    bool rthPossible = canNav && S.rthEnabled && nav.homeSet && nav.homeDistM > 10.0f;
    FsAction act = failsafeUpdate(s_fs, rxLost, true, s_wasThrottleLow, rthPossible,
                                  s_rth.phase == RthPhase::LANDED, nowMs, S.failsafeLandMs);
    if (!rxLost) {                                  // signal wapas
      if (armBox) { s_state = FcState::ARMED; s_fsPhase = FsPhase::NONE; s_rth.phase = RthPhase::IDLE; }
      else doDisarm();
    } else if (act == FsAction::DISARM || crashCheck(s_crash, att.roll, att.pitch, nowMs) || !imuHealthy) {
      doDisarm();
    } else if (act == FsAction::RTH && canNav) {
      if (s_fsPhase != FsPhase::RTH) {
        rthStart(s_rth, nav.gps.lat, nav.gps.lon, baroAltCm(), S.rthAltM, nowMs);
        s_fsPhase = FsPhase::RTH;
      }
    } else {
      if (s_fs.action == FsAction::RTH) {          // RTH ke beech GPS chala gaya
        s_fs.action = FsAction::LAND;              // -> land, aur land timer abhi se
        s_fs.startMs = nowMs;
      }
      s_fsPhase = FsPhase::LAND;
    }
  }
  if (!rxLost) s_prevArmBox = armBox;

  // ---------------- 8. Sticks -> setpoints ----------------
  int16_t rcCmd[4];
  rcCompute(rc, S, rcCmd);
  const bool flying = (s_state == FcState::ARMED || s_state == FcState::FAILSAFE);
  const bool throttleLow = rc[THROTTLE] < MINCHECK;
  if (s_state == FcState::ARMED) s_wasThrottleLow = throttleLow;

  bool angleMode = boxOn(boxes, BOXANGLE) || s_state == FcState::FAILSAFE;
  bool horizon   = !angleMode && boxOn(boxes, BOXHORIZON);
  float stick[3] = {(float)rcCmd[ROLL], (float)rcCmd[PITCH], (float)rcCmd[YAW]};
  float angleSet[2] = {stick[ROLL] * ANGLE_MAX_DEG / 500.0f, stick[PITCH] * ANGLE_MAX_DEG / 500.0f};
  int16_t throttle = rcCmd[THROTTLE];
  float altTarget = -1.0f;
  bool posHoldOn = false, rthOn = false;

  // ---- GPS: RTH / POS HOLD (v3, experimental) ----
  if (s_state == FcState::FAILSAFE && s_fsPhase == FsPhase::RTH && canNav) {
    RthOut o;
    rthUpdate(s_rth, nav.gps.lat, nav.gps.lon, nav.gps.velN, nav.gps.velE, nav.homeLat, nav.homeLon,
              nav.homeDistM, att.heading, baroAltCm(), baroVarioCms(), S, nowMs, dt, o);
    angleSet[ROLL] = o.angle[ROLL]; angleSet[PITCH] = o.angle[PITCH];
    stick[YAW] = 0;
    altTarget = o.altTargetCm;
    rthDone = o.done;
    rthOn = true;
  } else if (s_state == FcState::ARMED && canNav && nav.homeSet && boxOn(boxes, BOXGPSHOME)) {
    if (s_rth.phase == RthPhase::IDLE) rthStart(s_rth, nav.gps.lat, nav.gps.lon, baroAltCm(), S.rthAltM, nowMs);
    RthOut o;
    rthUpdate(s_rth, nav.gps.lat, nav.gps.lon, nav.gps.velN, nav.gps.velE, nav.homeLat, nav.homeLon,
              nav.homeDistM, att.heading, baroAltCm(), baroVarioCms(), S, nowMs, dt, o);
    angleSet[ROLL] = o.angle[ROLL]; angleSet[PITCH] = o.angle[PITCH];
    altTarget = o.altTargetCm;
    rthOn = true;
    if (o.done) doDisarm();
  } else {
    if (s_fsPhase != FsPhase::RTH) s_rth.phase = RthPhase::IDLE;
    if (s_state == FcState::ARMED && canNav && boxOn(boxes, BOXGPSHOLD)) {
      // Stick hilaya = pilot control, chhoda = wahin ruko
      bool sticksCentered = fabsf(stick[ROLL]) < 50 && fabsf(stick[PITCH]) < 50;
      if (!s_pos.active || !sticksCentered) posHoldStart(s_pos, nav.gps.lat, nav.gps.lon);
      if (sticksCentered) {
        float ph[2];
        posHoldUpdate(s_pos, nav.gps.lat, nav.gps.lon, nav.gps.velN, nav.gps.velE,
                      att.heading, S, dt, 100.0f, ph);
        angleSet[ROLL] = ph[ROLL]; angleSet[PITCH] = ph[PITCH];
      }
      posHoldOn = true;
    } else {
      s_pos.active = false;
    }
  }
  if (rthOn || posHoldOn) { angleMode = true; horizon = false; }

  // ---- ALT HOLD (v2, experimental) ----
  const bool fsLand = (s_state == FcState::FAILSAFE && s_fsPhase == FsPhase::LAND);
  bool altOn = flying && !fsLand && baroAvailable() && (boxOn(boxes, BOXBARO) || altTarget >= 0);
  if (altOn) {
    if (!s_alt.active) altHoldStart(s_alt, baroAltCm(), (int16_t)s_hoverThr, (int16_t)rc[THROTTLE]);
    if (altTarget >= 0) s_alt.targetCm = altTarget;
    throttle = altHoldUpdate(s_alt, baroAltCm(), baroVarioCms(), (int16_t)rc[THROTTLE],
                             altTarget < 0 && s_state == FcState::ARMED, S, dt);
  } else {
    s_alt.active = false;
  }

  // ---- FAILSAFE LAND: seedha + dheere neeche ----
  if (fsLand) {
    angleSet[ROLL] = angleSet[PITCH] = 0;
    stick[YAW] = 0;
    throttle = (int16_t)fconstrain(s_hoverThr - 50.0f, S.minThrottle, 1700.0f);
  }

  // ---------------- 9. PID ----------------
  float axisOut[3] = {0, 0, 0};
  const bool resetI = !flying || (s_state == FcState::ARMED && throttleLow && !altOn);
  const float maxRateRP  = 200.0f + 2.0f * S.rollPitchRate;
  const float maxRateYaw = 200.0f + 2.0f * S.yawRate;
  const float levelKp    = S.pid[PIDLEVEL][0] * LEVEL_P_SCALE;
  for (int ax = ROLL; ax <= PITCH; ax++) {
    float acroRate = stick[ax] / 500.0f * maxRateRP;
    float rateSet = acroRate;
    if (angleMode || horizon) {
      float ang = (ax == ROLL) ? att.roll : att.pitch;
      float lvl = fconstrain(levelKp * (angleSet[ax] - ang), -300.0f, 300.0f);
      if (angleMode) rateSet = lvl;
      else {
        float f = 1.0f - fabsf(stick[ax]) / 500.0f;      // HORIZON: beech me level, kinaare par acro
        rateSet = f * lvl + (1.0f - f) * acroRate;
      }
    }
    PidGains pg = pidGainsFromBytes(S.pid[ax == ROLL ? PIDROLL : PIDPITCH]);
    axisOut[ax] = pidStep(s_pid[ax], pg, rateSet, gyro[ax], dt, resetI, s_saturated, PID_OUT_LIMIT);
  }
  {
    float yawSet = stick[YAW] / 500.0f * maxRateYaw;
    PidGains pg = pidGainsFromBytes(S.pid[PIDYAW]);
    pg.kd = 0;
    float lim = fminf(PID_OUT_LIMIT, 100.0f + fabsf((float)rcCmd[YAW]));
    axisOut[YAW] = pidStep(s_pid[YAW], pg, yawSet, gyro[YAW], dt, resetI, s_saturated, lim);
  }

  // Hover throttle seekho (failsafe land ke liye)
  if (s_state == FcState::ARMED && !throttleLow && !altOn && angleMode &&
      fabsf(att.roll) < 10 && fabsf(att.pitch) < 10)
    s_hoverThr += 0.001f * (throttle - s_hoverThr);

  // ---------------- 10. Motors ----------------
  uint16_t m[4];
  const bool stillFlying = (s_state == FcState::ARMED || s_state == FcState::FAILSAFE);  // isi loop me disarm hua ho to nahi
  if (stillFlying) {
    if (s_state == FcState::ARMED && throttleLow && !altOn) {
      for (int i = 0; i < 4; i++) m[i] = S.minThrottle;        // zameen par idle, PID band
      s_saturated = false;
    } else {
      s_saturated = mixerCompute(throttle, axisOut, YAW_DIRECTION, S.minThrottle, S.maxThrottle, m);
    }
  } else if (s_escCal == 1) {
    for (int i = 0; i < 4; i++) m[i] = MAXTHROTTLE;
  } else if (s_escCal == 2) {
    for (int i = 0; i < 4; i++) m[i] = MINCOMMAND;
  } else if (motorTest) {
    for (int i = 0; i < 4; i++) m[i] = s_motorTest[i];
  } else {
    for (int i = 0; i < 4; i++) m[i] = S.minCommand;
  }
  motorsWrite(m);
  memcpy(s_motor, m, sizeof(m));

  // ---------------- 11. Snapshot (app, remote, housekeeping ke liye) ----------------
  Snapshot sn;
  sn.angle[ROLL] = att.roll;
  sn.angle[PITCH] = att.pitch;
  sn.heading = att.heading;
  for (int i = 0; i < 3; i++) {
    sn.rate[i] = gyro[i];
    sn.accAdc[i] = accAdc(i);
    sn.gyroAdc[i] = gyroAdc(i);
    sn.magAdc[i] = magAdc(i);
  }
  memcpy(sn.motor, s_motor, sizeof(sn.motor));
  memcpy(sn.rc, rc, sizeof(sn.rc));
  memcpy(sn.rcCommand, rcCmd, sizeof(sn.rcCommand));
  sn.altCm = (int32_t)baroAltCm();
  sn.varioCms = (int16_t)baroVarioCms();
  sn.cycleUs = timingCycleUs();
  sn.cycleMaxUs = timingCycleMaxUs();
  sn.i2cErrors = i2cErrorCount();
  sn.sensors = (s_imuOk ? 1 : 0) | (baroAvailable() ? 2 : 0) | (magAvailable() ? 4 : 0) |
               ((navOn && nav.gps.updates > 0) ? 8 : 0);
  uint32_t act = 0;
  if (stillFlying) act |= 1u << BOXARM;
  if (angleMode) act |= 1u << BOXANGLE;
  if (horizon)   act |= 1u << BOXHORIZON;
  if (altOn)     act |= 1u << BOXBARO;
  if (magValid() && boxOn(boxes, BOXMAG)) act |= 1u << BOXMAG;
  if (rthOn)     act |= 1u << BOXGPSHOME;
  if (posHoldOn) act |= 1u << BOXGPSHOLD;
  if (boxOn(boxes, BOXBEEPER)) act |= 1u << BOXBEEPER;
  sn.boxActive = act;
  sn.state = s_state;
  sn.fsPhase = s_fsPhase;
  sn.armBlock = s_armBlock;
  sn.rxFailsafe = rxLost ? 1 : 0;
  sn.tuneActive = s_tune.active ? 1 : 0;
  sn.escCalStep = s_escCal;
  sn.loopCount = s_loop;
  sn.debug[0] = (int16_t)s_hoverThr;
  sn.debug[1] = (int16_t)timingWorkUs();
  sn.debug[2] = (int16_t)axisOut[ROLL];
  sn.debug[3] = (int16_t)axisOut[PITCH];
  snapshotPublish(sn);
  (void)rxEver;
  (void)rthDone;
}
