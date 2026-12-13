#pragma once
// =====================================================================
//  config.h  -  saare pins + hardware choice. Hardware badle to SIRF ye file.
//  ESP32-WROOM-32 DevKit V1 (30-pin), MultiWii logic ka ESP32 port.
// =====================================================================

// ---------------- Motors (MultiWii QUAD-X order) ----------------
//            FRONT
//     M4 (CW)      M2 (CCW)
//          \  FC  /
//     M3 (CCW)     M1 (CW)
#define PIN_MOTOR1      25    // Rear-Right  (CW)   motor[0]
#define PIN_MOTOR2      26    // Front-Right (CCW)  motor[1]
#define PIN_MOTOR3      32    // Rear-Left   (CCW)  motor[2]
#define PIN_MOTOR4      33    // Front-Left  (CW)   motor[3]

// ---------------- ESC ----------------
#define ESC_PWM         0
#define ESC_DSHOT600    1
#define ESC_PROTOCOL    ESC_PWM   // SimonK = sirf PWM. BLHeli_S/Bluejay/AM32 par DShot600 bhi.
#define ESC_PWM_HZ      400       // SimonK/BLHeli 400 Hz theek chalate hain
#define MINCOMMAND      1000      // disarmed
#define MINTHROTTLE     1150      // armed idle (T05 me adjust karo)
#define MAXTHROTTLE     2000
#define MOTOR_TEST_MAX  1300      // app se motor test ki limit
#define YAW_DIRECTION   1         // yaw ulta ho to -1 (pehle props check karo!)

// ---------------- IMU (accel + gyro) ----------------
#define IMU_MPU6050     0         // purana: I2C, GPIO21/22
#define IMU_ICM20948    1         // SparkFun 9DoF ICM-20948, SPI. Sirf acc+gyro, iska mag BAND
#define IMU_TYPE        IMU_ICM20948

// ICM-20948 ka apna SPI bus (HSPI). nRF24 wale VSPI (18/19/23) se alag.
// GPIO12 kabhi mat lena (strapping pin, boot fail).
#define PIN_IMU_SCK     14        // -> SCLK
#define PIN_IMU_MOSI    15        // -> MOSI (SDI)
#define PIN_IMU_MISO    34        // <- MISO (SDO). Input-only pin, theek hai
#define PIN_IMU_CS      27        // -> CS
#define IMU_SPI_HZ      7000000   // ICM-20948 max 7 MHz

// ---------------- I2C (compass + BMP280; MPU6050 sirf IMU_MPU6050 me) ----------------
#define PIN_I2C_SDA     21
#define PIN_I2C_SCL     22
#define I2C_CLOCK_HZ    400000

// ---------------- nRF24L01 PA+LNA (VSPI) ----------------
#define PIN_NRF_CE      4
#define PIN_NRF_CSN     5         // SCK 18, MISO 19, MOSI 23
#define RF_CHANNEL      110       // transmitter ke config.h jaisa
#define RF_ADDRESS      "DRN01"   // transmitter jaisa
#define RF_PA           1         // 0 MIN, 1 LOW (bench), 2 HIGH, 3 MAX (field)
#define RX_FAILSAFE_MS  500

// ---------------- GPS (UART2) ----------------
#define PIN_GPS_RX      16        // GPS TX -> yahan
#define PIN_GPS_TX      17        // GPS RX <- yahan
#define GPS_BAUD        57600

// ---------------- Analog ----------------
#define PIN_VBAT        36        // VP, 100k / 22k divider (3S)
#define VBAT_DIVIDER    5.545f    // (100k + 22k) / 22k. T05/app se calibrate

// ---------------- Outputs ----------------
#define PIN_BUZZER      13        // BC547 ke through active buzzer
#define PIN_LED         2         // DevKit onboard LED

// ---------------- Optional sensors (0 = nahi laga) ----------------
#define USE_BARO        0         // BMP280       -> ALT HOLD (v2)
#define USE_MAG         0         // IST8310 (Holybro M8N GPS ke andar, SDA/SCL 21/22) -> heading, GPS (v3)
#define USE_GPS         0         // Holybro M8N UBX -> POS HOLD, RTH (v3)

// ---------------- Sensor orientation (sensor_align.h dekho) ----------------
// ICM-20948: board par "A G" wale X arrow drone ke FRONT ki taraf, chip upar = ALIGN_CW0
// ("M" wale arrows magnetometer ke hain, unhe ignore karo)
#define IMU_ALIGN       ALIGN_CW0
#define MAG_ALIGN       ALIGN_CW0   // compass: T11 test se sahi value chuno (Holybro par aksar badalna padta hai)

// ---------------- App links (MSP) ----------------
#define USB_BAUD        115200
#define USE_BLUETOOTH   1
#define BT_NAME         "ESP32_FC"
#define USE_WIFI        1
#define WIFI_SSID       "ESP32_FC"
#define WIFI_PASS       "12345678"   // kam se kam 8 characters
#define WIFI_TCP_PORT   23

// ---------------- Flight ----------------
#define LOOP_HZ         500       // 1000 ko divide kare (500 ya 1000)
#define ANGLE_MAX_DEG   33        // ANGLE mode: full stick (rcCommand 450) ~ 30 deg
#define ARM_MAX_ANGLE   25        // isse zyada jhuka ho to arm nahi
#define CRASH_ANGLE     80        // isse zyada 1 s tak -> disarm
#define MINCHECK        1100      // throttle "neeche"
#define MAXCHECK        1900      // throttle "upar"

// ---------------- Debug ----------------
// 1 karoge to USB Serial par text aayega. App USB se jodna ho to 0 rakho.
#define FC_DEBUG        0
