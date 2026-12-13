# PID tuning

[← Guides](README.md)

## Steps

1. **Mechanics first:** balanced props, tight screws, IMU soft-mounted (foam / grommets), battery centred.
2. **Start from the defaults** (roll/pitch P 3.3, I 0.030, D 23; yaw P 6.8, I 0.045; level P 9.0).
3. **On a rod, ACRO mode, one axis at a time:**
   - Set I = 0 and D = 0. Raise P until fast shaking starts, then lower it by 30–40%.
   - Raise D until the drone settles quickly after a bump.
   - Raise I until slow drifting stops.
4. Do pitch after roll (often the same values).
5. Tune yaw in a hover.
6. Finally tune ANGLE mode's **Level P**.
7. Change values from the app (`MSP_SET_PID`), or in the field from the remote (below).

## Symptom → fix

| The drone… | Change |
|---|---|
| Shakes fast / buzzes | Lower P or D |
| Wobbles slowly | Raise P or lower I |
| Slowly drifts to one side | Raise I (or recalibrate ACC) |
| Bounces back after the stick is released | Raise D |
| Motors get hot | Lower D |
| Shakes only at high throttle | Lower P a little (TPA later) |

## Tuning from the remote

1. Disarmed: hold **BTN1 + BTN2** for 2 s → tune mode (5 short beeps).
2. Press and **release** BTN1 → roll + pitch P **+5%** (1 beep). BTN2 → **−5%** (long beep).
3. Hold both again for 2 s → **save** (long beep).

Tune mode ends when you arm. Values never change while flying.

Next: [Pre-flight checklist](preflight-checklist.md)
