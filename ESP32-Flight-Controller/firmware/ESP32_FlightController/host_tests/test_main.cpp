// =====================================================================
//  Host unit tests (PC par, bina ESP32). Flight logic ke pure modules check karte hain.
//  Chalao:  ./run.sh     (g++ chahiye)
// =====================================================================
#include <cstdio>
#include <cmath>
#include <cstring>
#include "../src/core/types.h"
#include "../src/config.h"
#include "../src/settings/settings.h"
#include "../src/settings/defaults.h"
#include "../src/rx/rx.h"
#include "../src/flight/imu.h"
#include "../src/flight/pid.h"
#include "../src/flight/mixer.h"
#include "../src/flight/modes.h"
#include "../src/flight/althold.h"
#include "../src/flight/arming.h"
#include "../src/flight/failsafe.h"
#include "../src/flight/tuning.h"
#include "../src/nav/geo_math.h"
#include "../src/nav/poshold.h"
#include "../src/nav/rth.h"
#include "../src/comms/msp_frame.h"
#include "../src/drivers/gps_ublox.h"
#include "../src/drivers/esc_dshot.h"
#include "../src/shared/protocol.h"
#include "../src/sensors/sensor_align.h"

static int g_pass = 0, g_fail = 0;
#define CHECK(cond, msg) do { if (cond) { g_pass++; } else { g_fail++; printf("  FAIL: %s  (%s:%d)\n", msg, __FILE__, __LINE__); } } while (0)
#define NEAR(a, b, tol) (fabs((double)(a) - (double)(b)) <= (tol))

// ---------------------------------------------------------------- mixer
static void testMixer() {
  printf("[mixer]\n");
  uint16_t m[4];
  float ax[3] = {0, 0, 0};
  mixerCompute(1500, ax, 1, 1150, 2000, m);
  CHECK(m[0] == 1500 && m[1] == 1500 && m[2] == 1500 && m[3] == 1500, "zero PID = sab barabar");

  float roll[3] = {100, 0, 0};                 // + roll output -> right wing neeche -> left motors upar
  mixerCompute(1500, roll, 1, 1150, 2000, m);
  CHECK(m[2] == 1600 && m[3] == 1600 && m[0] == 1400 && m[1] == 1400, "ROLL+ : M3,M4 (left) up, M1,M2 down");

  float pitch[3] = {0, 100, 0};                // + pitch -> nose neeche -> rear motors upar
  mixerCompute(1500, pitch, 1, 1150, 2000, m);
  CHECK(m[0] == 1600 && m[2] == 1600 && m[1] == 1400 && m[3] == 1400, "PITCH+ : M1,M3 (rear) up");

  float yaw[3] = {0, 0, 100};                  // + yaw -> nose right -> CCW motors (M2,M3) up
  mixerCompute(1500, yaw, 1, 1150, 2000, m);
  CHECK(m[1] == 1600 && m[2] == 1600 && m[0] == 1400 && m[3] == 1400, "YAW+ : CCW M2,M3 up");

  float big[3] = {200, 0, 0};
  bool sat = mixerCompute(1900, big, 1, 1150, 2000, m);
  CHECK(sat, "saturation flag");
  CHECK(m[2] == 2000 && m[3] == 2000 && m[0] == 1600 && m[1] == 1600, "saturation: sab se barabar ghatao (roll diff bachta hai)");

  mixerCompute(1000, ax, 1, 1150, 2000, m);
  CHECK(m[0] == 1150, "minThrottle clamp");
}

// ---------------------------------------------------------------- PID
static void testPid() {
  printf("[pid]\n");
  uint8_t b[3] = {33, 30, 23};
  PidGains g = pidGainsFromBytes(b);
  CHECK(NEAR(g.kp, 0.66, 1e-4) && NEAR(g.ki, 3.0, 1e-4) && NEAR(g.kd, 0.0115, 1e-5), "gain scaling");
  PidAxis a;
  float out = pidStep(a, g, 100, 0, 0.002f, false, false, 400);
  CHECK(out > 0, "error + -> output +");
  CHECK(NEAR(out, 0.66 * 100 + 3.0 * 100 * 0.002, 0.01), "P + I pehla step");
  for (int i = 0; i < 100000; i++) pidStep(a, g, 100, 0, 0.002f, false, false, 400);
  CHECK(NEAR(a.iTerm, PID_I_LIMIT, 0.01), "I limit (anti-windup)");
  pidStep(a, g, 100, 0, 0.002f, true, false, 400);
  CHECK(a.iTerm == 0, "I reset");
  // D measurement par: setpoint jump se D nahi
  PidAxis d; PidGains gd = {0, 0, 0.0115f};
  pidStep(d, gd, 0, 0, 0.002f, false, false, 400);
  float o1 = pidStep(d, gd, 500, 0, 0.002f, false, false, 400);
  CHECK(o1 == 0, "D setpoint jump ko ignore kare");
  float o2 = pidStep(d, gd, 0, 50, 0.002f, false, false, 400);
  CHECK(o2 < 0, "D: measurement badhe to output kam (damping)");
  float o3 = pidStep(a, g, 10000, 0, 0.002f, false, false, 400);
  CHECK(o3 <= 400, "output limit");
}

// ---------------------------------------------------------------- RC
static void testRc() {
  printf("[rc]\n");
  Settings s; settingsDefaults(s);
  uint16_t rc[RC_CHANS] = {1500, 1500, 1500, 1000, 1000, 1000, 1000, 1000};
  int16_t c[4];
  rcCompute(rc, s, c);
  CHECK(c[ROLL] == 0 && c[PITCH] == 0 && c[YAW] == 0, "center = 0");
  CHECK(c[THROTTLE] == s.minThrottle, "throttle low = minThrottle");
  rc[ROLL] = 2000; rc[PITCH] = 1000; rc[THROTTLE] = 2000;
  rcCompute(rc, s, c);
  CHECK(c[ROLL] == 450, "full right = 450 (rcRate 0.9)");
  CHECK(c[PITCH] == -450, "full back = -450");
  CHECK(c[THROTTLE] == s.maxThrottle, "throttle full = maxThrottle");
  rc[ROLL] = 1503; rcCompute(rc, s, c);
  CHECK(c[ROLL] == 0, "deadband");
  rc[ROLL] = 1750; rcCompute(rc, s, c);
  CHECK(c[ROLL] > 0 && c[ROLL] < 225, "expo: half stick < half output");
  rc[THROTTLE] = 1550; rcCompute(rc, s, c);
  CHECK(NEAR(c[THROTTLE], s.minThrottle + (s.maxThrottle - s.minThrottle) / 2, 3), "throttle mid linear");
  CHECK(auxPosition(1000) == 0 && auxPosition(1500) == 1 && auxPosition(2000) == 2, "aux positions");
}

// ---------------------------------------------------------------- modes
static void testModes() {
  printf("[modes]\n");
  Settings s; settingsDefaults(s);
  uint16_t rc[RC_CHANS] = {1500, 1500, 1500, 1000, 1000, 1000, 1000, 1000};
  uint32_t m = modesCompute(rc, s.activate);
  CHECK(!boxOn(m, BOXARM), "ARM switch neeche = ARM box off");
  CHECK(boxOn(m, BOXANGLE), "MODE upar (1000) = ANGLE");
  rc[AUX1_CH] = 2000; rc[AUX2_CH] = 2000;
  m = modesCompute(rc, s.activate);
  CHECK(boxOn(m, BOXARM), "ARM switch upar = ARM");
  CHECK(!boxOn(m, BOXANGLE), "MODE neeche (2000) = ACRO");
  rc[AUX2_CH] = 1500;
  CHECK(boxOn(modesCompute(rc, s.activate), BOXANGLE), "MODE beech = ANGLE");
}

// ---------------------------------------------------------------- IMU
static void accFromAttitude(float rollDeg, float pitchDeg, float acc[3]) {
  float r = rollDeg * DEG2RAD, p = pitchDeg * DEG2RAD;
  acc[0] = -sinf(p); acc[1] = sinf(r) * cosf(p); acc[2] = cosf(r) * cosf(p);
}

static void testImu() {
  printf("[imu]\n");
  float acc[3], rate[3] = {0, 0, 0};
  imuReset();
  accFromAttitude(20, 0, acc);
  for (int i = 0; i < 10; i++) imuUpdate(rate, acc, nullptr, 0, 0.002f);
  CHECK(NEAR(imuGet().roll, 20, 0.5) && NEAR(imuGet().pitch, 0, 0.5), "static roll 20 (right wing neeche = +)");
  imuReset();
  accFromAttitude(0, 15, acc);
  for (int i = 0; i < 10; i++) imuUpdate(rate, acc, nullptr, 0, 0.002f);
  CHECK(NEAR(imuGet().pitch, 15, 0.5), "static pitch 15 (nose neeche = +)");

  // Gyro integration: 50 deg/s roll for 0.6 s, acc consistent -> ~30 deg
  imuReset();
  accFromAttitude(0, 0, acc);
  imuUpdate(rate, acc, nullptr, 0, 0.002f);
  float truth = 0;
  for (int i = 0; i < 300; i++) {
    float rr[3] = {50, 0, 0};
    truth += 50 * 0.002f;
    accFromAttitude(truth, 0, acc);
    imuUpdate(rr, acc, nullptr, 0, 0.002f);
  }
  CHECK(NEAR(imuGet().roll, truth, 1.0), "gyro roll integration follows truth");

  // Vibration: acc galat (2 g) -> ignore, gyro par chale
  imuReset();
  accFromAttitude(0, 0, acc);
  imuUpdate(rate, acc, nullptr, 0, 0.002f);
  float bad[3] = {0, 2.0f, 0};
  for (int i = 0; i < 200; i++) imuUpdate(rate, bad, nullptr, 0, 0.002f);
  CHECK(NEAR(imuGet().roll, 0, 0.5), "2 g acc spike ignore");

  // Heading: gyro yaw + (nose right) -> heading badhe
  imuReset();
  accFromAttitude(0, 0, acc);
  for (int i = 0; i < 500; i++) { float y[3] = {0, 0, 90}; imuUpdate(y, acc, nullptr, 0, 0.002f); }
  CHECK(NEAR(imuGet().heading, 90, 1.0), "yaw 90 deg/s x 1 s = heading 90");

  // Magnetometer heading: nose north / east (field: north + down, sensor X aage Y left Z upar)
  imuReset();
  float magN[3] = {0.4f, 0.0f, -0.3f};                      // nose north: field aage + neeche
  for (int i = 0; i < 2000; i++) imuUpdate(rate, acc, magN, 0, 0.002f);
  CHECK(NEAR(imuGet().heading, 0, 1.0), "mag: nose north = 0");
  imuReset();
  float magE[3] = {0.0f, 0.4f, -0.3f};                      // nose east: north left me
  for (int i = 0; i < 2000; i++) imuUpdate(rate, acc, magE, 0, 0.002f);
  CHECK(NEAR(imuGet().heading, 90, 1.0), "mag: nose east = 90");
  imuReset();
  float magW[3] = {0.0f, -0.4f, -0.3f};
  for (int i = 0; i < 2000; i++) imuUpdate(rate, acc, magW, 0, 0.002f);
  CHECK(NEAR(imuGet().heading, -90, 1.0), "mag: nose west = -90");
}

// ---------------------------------------------------------------- closed loop (physics)
// Ek axis ka rigid body: angular accel = K * (motor difference). IMU + PID + mixer ka poora sign chain.
static float simulateAxis(int axis, float startDeg, bool angleMode, float seconds, float* maxAbsAfter1s) {
  Settings s; settingsDefaults(s);
  imuReset();
  PidAxis pid;
  float ang = startDeg, rate = 0;            // deg, deg/s (truth)
  const float dt = 0.002f;
  float acc[3];
  float motorUs[4] = {1500, 1500, 1500, 1500};
  *maxAbsAfter1s = 0;
  for (int i = 0; i < (int)(seconds / dt); i++) {
    if (axis == ROLL) accFromAttitude(ang, 0, acc); else accFromAttitude(0, ang, acc);
    float r[3] = {0, 0, 0}; r[axis] = rate;
    imuUpdate(r, acc, nullptr, 0, dt);
    ImuOut o = imuGet();
    float meas = axis == ROLL ? o.roll : o.pitch;
    float rateSet = angleMode ? fconstrain(s.pid[PIDLEVEL][0] * LEVEL_P_SCALE * (0 - meas), -300, 300) : 0;
    PidGains g = pidGainsFromBytes(s.pid[axis == ROLL ? PIDROLL : PIDPITCH]);
    float out = pidStep(pid, g, rateSet, rate, dt, false, false, PID_OUT_LIMIT);
    float axOut[3] = {0, 0, 0}; axOut[axis] = out;
    uint16_t m[4];
    mixerCompute(1500, axOut, 1, s.minThrottle, s.maxThrottle, m);
    for (int k = 0; k < 4; k++) motorUs[k] += (m[k] - motorUs[k]) * (dt / 0.03f);   // motor lag 30 ms
    // torque: ROLL+ = left (M3,M4) - right (M1,M2); PITCH+ = rear (M1,M3) - front (M2,M4)
    float diff = axis == ROLL ? (motorUs[2] + motorUs[3] - motorUs[0] - motorUs[1])
                              : (motorUs[0] + motorUs[2] - motorUs[1] - motorUs[3]);
    float angAcc = 8.0f * diff;              // deg/s^2 per us (450 class quad, andaza)
    rate += angAcc * dt;
    ang += rate * dt;
    if (i * dt > 1.0f && fabsf(ang) > *maxAbsAfter1s) *maxAbsAfter1s = fabsf(ang);
  }
  return ang;
}

static void testClosedLoop() {
  printf("[closed loop: IMU + PID + mixer + physics]\n");
  float mx;
  float end = simulateAxis(ROLL, 20, true, 3.0f, &mx);
  printf("    ROLL  20 deg se ANGLE mode: 3 s baad %.2f deg (1 s ke baad max %.2f)\n", end, mx);
  CHECK(fabsf(end) < 2.0f, "ROLL: jhuka drone khud seedha ho");
  CHECK(mx < 10.0f, "ROLL: 1 s baad oscillation nahi");
  end = simulateAxis(PITCH, -15, true, 3.0f, &mx);
  printf("    PITCH -15 deg se ANGLE mode: 3 s baad %.2f deg (1 s ke baad max %.2f)\n", end, mx);
  CHECK(fabsf(end) < 2.0f, "PITCH: jhuka drone khud seedha ho");
  CHECK(mx < 10.0f, "PITCH: oscillation nahi");
}

// ---------------------------------------------------------------- arming / failsafe / crash
static void testArming() {
  printf("[arming]\n");
  ArmInputs in = {};
  in.switchWasOff = true; in.throttleRc = 1000; in.imuOk = true; in.gyroCalibrated = true;
  in.accCalibrated = true; in.cycleMaxUs = 2010;
  CHECK(armingCheck(in) == 0, "sab theek = arm");
  ArmInputs t = in; t.throttleRc = 1300;   CHECK(armingCheck(t) & ARMBLK_THROTTLE, "throttle upar = block");
  t = in; t.roll = 30;                     CHECK(armingCheck(t) & ARMBLK_ANGLE, "30 deg jhuka = block");
  t = in; t.rxFailsafe = true;             CHECK(armingCheck(t) & ARMBLK_RX, "remote nahi = block");
  t = in; t.switchWasOff = false;          CHECK(armingCheck(t) & ARMBLK_SWITCH_RESET, "switch ON par boot = block");
  t = in; t.accCalibrated = false;         CHECK(armingCheck(t) & ARMBLK_ACC_CAL, "ACC cal nahi = block");
  t = in; t.batteryCritical = true;        CHECK(armingCheck(t) & ARMBLK_BATTERY, "battery critical = block");
  t = in; t.motorTestOrEscCal = true;      CHECK(armingCheck(t) & ARMBLK_MOTOR_TEST, "motor test = block");
  t = in; t.cycleMaxUs = 4000;             CHECK(armingCheck(t) & ARMBLK_LOOP_TIME, "loop slow = block");
  CrashDetector c;
  CHECK(!crashCheck(c, 85, 0, 1000), "crash: turant nahi");
  CHECK(!crashCheck(c, 85, 0, 1500), "crash: 0.5 s nahi");
  CHECK(crashCheck(c, 85, 0, 2100), "crash: 1 s baad haan");
  CHECK(!crashCheck(c, 10, 0, 2200), "crash reset");
}

static void testFailsafe() {
  printf("[failsafe]\n");
  Failsafe f;
  CHECK(failsafeUpdate(f, false, true, false, false, false, 0, 15000) == FsAction::NONE, "link ok = none");
  CHECK(failsafeUpdate(f, true, true, true, false, false, 100, 15000) == FsAction::DISARM, "zameen par = turant disarm");
  Failsafe g;
  CHECK(failsafeUpdate(g, true, true, false, false, false, 100, 15000) == FsAction::LAND, "hawa me, GPS nahi = LAND");
  CHECK(failsafeUpdate(g, true, true, false, false, false, 10000, 15000) == FsAction::LAND, "10 s: abhi LAND");
  CHECK(failsafeUpdate(g, true, true, false, false, false, 15200, 15000) == FsAction::DISARM, "15 s baad disarm");
  CHECK(failsafeUpdate(g, false, true, false, false, false, 15300, 15000) == FsAction::NONE, "signal wapas = reset");
  Failsafe h;
  CHECK(failsafeUpdate(h, true, true, false, true, false, 0, 15000) == FsAction::RTH, "GPS ho = RTH");
  CHECK(failsafeUpdate(h, true, true, false, true, true, 500, 15000) == FsAction::DISARM, "RTH landed = disarm");
}

// ---------------------------------------------------------------- tuning
static void testTuning() {
  printf("[tuning]\n");
  Settings s; settingsDefaults(s);
  Tuning t;
  uint16_t rc[RC_CHANS] = {1500, 1500, 1500, 1000, 1000, 1000, 1000, 1000};
  rc[AUX3_CH] = rc[AUX4_CH] = 2000;
  CHECK(tuningUpdate(t, rc, true, s, 1000) == TuneEvent::NONE, "dono button: turant nahi");
  CHECK(tuningUpdate(t, rc, true, s, 3100) == TuneEvent::ENTER, "2 s baad ENTER");
  rc[AUX3_CH] = 1000; tuningUpdate(t, rc, true, s, 3200);
  rc[AUX4_CH] = 1000; CHECK(tuningUpdate(t, rc, true, s, 3300) == TuneEvent::NONE, "combo chhodne par step nahi");
  uint8_t p0 = s.pid[PIDROLL][0];
  rc[AUX3_CH] = 2000; tuningUpdate(t, rc, true, s, 4000);
  rc[AUX3_CH] = 1000; CHECK(tuningUpdate(t, rc, true, s, 4100) == TuneEvent::UP, "BTN1 = UP");
  CHECK(s.pid[PIDROLL][0] > p0 && s.pid[PIDPITCH][0] == s.pid[PIDROLL][0], "P badha (roll + pitch)");
  rc[AUX4_CH] = 2000; tuningUpdate(t, rc, true, s, 5000);
  rc[AUX4_CH] = 1000; CHECK(tuningUpdate(t, rc, true, s, 5100) == TuneEvent::DOWN, "BTN2 = DOWN");
  CHECK(tuningUpdate(t, rc, false, s, 5200) == TuneEvent::EXIT, "arm hote hi tune mode band");
  CHECK(settingsSaveRequested(), "exit par save request");
}

// ---------------------------------------------------------------- settings
static void testSettings() {
  printf("[settings]\n");
  Settings a, b;
  settingsDefaults(a); settingsDefaults(b);
  CHECK(settingsCrc(a) == settingsCrc(b), "defaults deterministic");
  CHECK(a.crc == settingsCrc(a), "defaults CRC sahi");
  b.pid[PIDROLL][0]++;
  CHECK(settingsCrc(a) != settingsCrc(b), "1 byte badla = CRC badla");
  CHECK(a.pid[PIDROLL][0] == 33 && a.pid[PIDLEVEL][0] == 90 && a.rcRate8 == 90, "MultiWii defaults");
}

// ---------------------------------------------------------------- MSP
static void testMsp() {
  printf("[msp]\n");
  MspParser p;
  const uint8_t req[] = {'x', 'y', '$', 'M', '<', 0, 108, 108};   // garbage + ATTITUDE
  int got = 0;
  for (uint8_t c : req) if (mspParse(p, c)) { got++; CHECK(p.cmd == 108 && p.size == 0, "cmd 108 parsed"); }
  CHECK(got == 1, "ek request mila");
  uint8_t pid[] = {'$', 'M', '<', 3, 202, 1, 2, 3, 0};
  pid[8] = 3 ^ 202 ^ 1 ^ 2 ^ 3;
  got = 0;
  for (uint8_t c : pid) if (mspParse(p, c)) { got++; CHECK(p.payload[0] == 1 && p.payload[2] == 3, "payload"); }
  CHECK(got == 1, "payload wala request");
  uint8_t badchk[] = {'$', 'M', '<', 0, 100, 99};
  got = 0; for (uint8_t c : badchk) if (mspParse(p, c)) got++;
  CHECK(got == 0, "galat checksum reject");
  MspReply r;
  r.begin(108); r.w16(123); r.w16((uint16_t)-45); r.w16(90); r.end();
  CHECK(r.buf[0] == '$' && r.buf[1] == 'M' && r.buf[2] == '>' && r.buf[3] == 6 && r.buf[4] == 108, "reply header");
  uint8_t c = 0; for (int i = 3; i < r.len - 1; i++) c ^= r.buf[i];
  CHECK(c == r.buf[r.len - 1], "reply checksum");
  CHECK(r.len == 12, "reply length");
}

// ---------------------------------------------------------------- GPS / geo / nav
static void testGeo() {
  printf("[geo]\n");
  float d, b;
  geoDistBearing(230000000, 870000000, 230100000, 870000000, d, b);    // 0.01 deg north
  CHECK(NEAR(d, 1113.2, 2) && NEAR(b, 0, 0.1), "0.01 deg north = 1113 m, bearing 0");
  geoDistBearing(230000000, 870000000, 230000000, 870100000, d, b);    // east
  CHECK(NEAR(b, 90, 0.1) && NEAR(d, 1113.2 * cos(23 * M_PI / 180), 2), "east = 90 deg, cos(lat)");
  geoDistBearing(230000000, 870000000, 229900000, 869900000, d, b);
  CHECK(NEAR(b, 180 + 42.6, 1.5), "south-west bearing");
}

static void testPosHold() {
  printf("[poshold]\n");
  Settings s; settingsDefaults(s);
  PosHold p;
  posHoldStart(p, 230000000, 870000000);
  float out[2];
  // drone target se 5 m SOUTH me, nose north -> aage jao (pitch +)
  posHoldUpdate(p, 229999551, 870000000, 0, 0, 0, s, 0.002f, 100, out);
  CHECK(out[PITCH] > 0 && NEAR(out[ROLL], 0, 0.01), "target north, nose north -> pitch + (aage)");
  // nose east (heading 90): target north = drone ke left -> roll - (left)
  posHoldUpdate(p, 229999551, 870000000, 0, 0, 90, s, 0.002f, 100, out);
  CHECK(out[ROLL] < 0 && NEAR(out[PITCH], 0, 0.05), "nose east -> left jhuko (roll -)");
  // Already target par, north ki speed 1 m/s -> brake (pitch -)
  posHoldStart(p, 230000000, 870000000);
  posHoldUpdate(p, 230000000, 870000000, 100, 0, 0, s, 0.002f, 100, out);
  CHECK(out[PITCH] < 0, "aage ja raha hai -> brake (pitch -)");
}

static void testRth() {
  printf("[rth]\n");
  Settings s; settingsDefaults(s);
  Rth r; RthOut o;
  rthStart(r, 230000000, 870000000, 500, 20, 0);
  CHECK(r.phase == RthPhase::CLIMB && NEAR(r.altTargetCm, 2000, 1), "CLIMB to 20 m");
  rthUpdate(r, 230000000, 870000000, 0, 0, 229990000, 870000000, 111, 0, 1960, 0, s, 100, 0.002f, o);
  CHECK(r.phase == RthPhase::FLY, "height mili -> FLY");
  rthUpdate(r, 229990100, 870000000, 0, 0, 229990000, 870000000, 1.1f, 0, 2000, 0, s, 200, 0.002f, o);
  CHECK(r.phase == RthPhase::HOVER, "home pahuncha -> HOVER");
  rthUpdate(r, 229990000, 870000000, 0, 0, 229990000, 870000000, 0, 0, 2000, 0, s, 3300, 0.002f, o);
  CHECK(r.phase == RthPhase::DESCEND, "3 s -> DESCEND");
  float before = r.altTargetCm;
  rthUpdate(r, 229990000, 870000000, 0, 0, 229990000, 870000000, 0, 0, 1900, -40, s, 3400, 0.1f, o);
  CHECK(r.altTargetCm < before, "descend: target neeche");
  rthUpdate(r, 229990000, 870000000, 0, 0, 229990000, 870000000, 0, 0, 30, 0, s, 3500, 0.002f, o);
  rthUpdate(r, 229990000, 870000000, 0, 0, 229990000, 870000000, 0, 0, 30, 0, s, 5600, 0.002f, o);
  rthUpdate(r, 229990000, 870000000, 0, 0, 229990000, 870000000, 0, 0, 30, 0, s, 5700, 0.002f, o);
  CHECK(o.done, "zameen par 2 s -> LANDED");
}

static void testAltHold() {
  printf("[althold]\n");
  Settings s; settingsDefaults(s);
  AltHold h;
  altHoldStart(h, 1000, 1450, 1500);
  int16_t t = altHoldUpdate(h, 1000, 0, 1500, true, s, 0.002f);
  CHECK(NEAR(t, 1450, 1), "target par = hover throttle");
  t = altHoldUpdate(h, 900, 0, 1500, true, s, 0.002f);
  CHECK(t > 1450, "neeche hai -> throttle badhe");
  t = altHoldUpdate(h, 1100, 0, 1500, true, s, 0.002f);
  CHECK(t < 1460, "upar hai -> throttle kam");
  float tg = h.targetCm;
  altHoldUpdate(h, 1000, 0, 1800, true, s, 0.1f);
  CHECK(h.targetCm > tg, "stick upar -> target upar");
}

static void testUbx() {
  printf("[ubx]\n");
  uint8_t pl[92] = {0};
  pl[20] = 3; pl[21] = 1; pl[23] = 9;
  int32_t lon = 873000000, lat = 235000000, hmsl = 75000, vn = 1500, gs = 2000, head = 9000000;
  memcpy(pl + 24, &lon, 4); memcpy(pl + 28, &lat, 4); memcpy(pl + 36, &hmsl, 4);
  memcpy(pl + 48, &vn, 4); memcpy(pl + 60, &gs, 4); memcpy(pl + 64, &head, 4);
  uint16_t pdop = 150; memcpy(pl + 76, &pdop, 2);
  uint8_t frame[100];
  frame[0] = 0xB5; frame[1] = 0x62; frame[2] = 0x01; frame[3] = 0x07; frame[4] = 92; frame[5] = 0;
  memcpy(frame + 6, pl, 92);
  uint8_t a = 0, b = 0;
  for (int i = 2; i < 98; i++) { a += frame[i]; b += a; }
  frame[98] = a; frame[99] = b;
  UbxParser p; GpsData g = {};
  int msgs = 0;
  for (int i = 0; i < 100; i++) if (p.feed(frame[i]) && ubxDecodeNavPvt(p, g)) msgs++;
  CHECK(msgs == 1, "NAV-PVT parse");
  CHECK(g.fix == 3 && g.numSat == 9 && g.lat == lat && g.lon == lon, "fix/sats/lat/lon");
  CHECK(g.altCm == 7500 && g.velN == 150 && g.groundSpeed == 200 && g.groundCourse == 900 && g.pdop == 150, "alt/vel/course/pdop");
  frame[50] ^= 0xFF; msgs = 0;
  for (int i = 0; i < 100; i++) if (p.feed(frame[i]) && ubxDecodeNavPvt(p, g)) msgs++;
  CHECK(msgs == 0, "corrupt frame reject");
}

static void testDshotAndProtocol() {
  printf("[dshot + rc packet + align]\n");
  CHECK(dshotPacket(1046, false) == 0x82C6, "DShot 1046 -> 0x82C6 (reference)");
  CHECK(dshotValueFromUs(1000) == 0 && dshotValueFromUs(2000) == 2047 && dshotValueFromUs(1001) >= 48, "DShot range");
  RcPacket pk = {};
  pk.seq = 5;
  for (int i = 0; i < CH_COUNT; i++) pk.ch[i] = 1500;
  pk.crc = xorCrc((uint8_t*)&pk, sizeof(pk) - 1);
  CHECK(rcPacketValid(pk), "valid packet");
  pk.ch[2] = 2500; pk.crc = xorCrc((uint8_t*)&pk, sizeof(pk) - 1);
  CHECK(!rcPacketValid(pk), "out of range reject");
  pk.ch[2] = 1500; pk.crc ^= 1;
  CHECK(!rcPacketValid(pk), "crc reject");
  CHECK(sizeof(RcPacket) == 19 && sizeof(Telemetry) == 4, "packet sizes (remote ke saath same)");
  int16_t in[3] = {100, 200, 300}, out[3];
  alignApply(ALIGN_CW90, in, out);
  CHECK(out[0] == 200 && out[1] == -100 && out[2] == 300, "CW90: sensor X = body right");
  alignApply(ALIGN_CW0_FLIP, in, out);
  CHECK(out[0] == 100 && out[1] == -200 && out[2] == -300, "flip");
}

int main() {
  testMixer();
  testPid();
  testRc();
  testModes();
  testImu();
  testClosedLoop();
  testArming();
  testFailsafe();
  testTuning();
  testSettings();
  testMsp();
  testGeo();
  testPosHold();
  testRth();
  testAltHold();
  testUbx();
  testDshotAndProtocol();
  printf("\n==== %d passed, %d failed ====\n", g_pass, g_fail);
  return g_fail ? 1 : 0;
}
