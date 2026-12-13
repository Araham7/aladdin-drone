#!/bin/sh
# Host unit tests: PC par flight logic check (g++ chahiye)
cd "$(dirname "$0")"
S=../src
g++ -std=gnu++17 -O1 -Wall -Wextra -Wno-unused-parameter -DHOST_TEST \
  test_main.cpp \
  $S/settings/settings.cpp $S/rx/rx.cpp \
  $S/flight/imu.cpp $S/flight/pid.cpp $S/flight/mixer.cpp $S/flight/modes.cpp \
  $S/flight/althold.cpp $S/flight/arming.cpp $S/flight/failsafe.cpp $S/flight/tuning.cpp \
  $S/nav/geo_math.cpp $S/nav/poshold.cpp $S/nav/rth.cpp \
  -lm -o host_tests.out && ./host_tests.out
