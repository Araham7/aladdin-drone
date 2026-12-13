# T08 – PID single axis (rod / test stand par)

Ye test **main firmware** se hota hai (alag sketch nahi), kyunki isme asli PID, mixer aur arming chahiye.

## Setup

1. Drone ko ek rod par baandho taaki sirf **ROLL** axis me jhool sake (rod aage se peeche, drone ke beech se).
2. Propeller lagao (pehli baar is test me). Log aur haath door.
3. Main firmware upload, ACC calibrate (app), remote ON.

## Steps

1. MODE switch = ANGLE. ARM karo, throttle dheere-dheere ~hover tak.
2. Drone ko sthir rehna chahiye. Haath se halka dhakka do: jaldi wapas seedha ho, kaanpe nahi.
3. App se PID badlo (MSP_SET_PID), har badlav ke baad test:
   - Tez kaanpna → ROLL P ya D kam
   - Dheere jhoolna → P badhao
   - Ek taraf dheere bahakna → I badhao
4. ROLL ho gaya to rod ghuma ke **PITCH** (aksar same values).
5. Pasand aaye to app me **Save** (MSP_EEPROM_WRITE).

## Remote se tuning (bina phone)

Disarmed → BTN1 + BTN2 dono 2 s → 3 beep (tune mode).
BTN1 = P +5%, BTN2 = P −5%. Dono phir 2 s → save + lambi beep.

## PASS

Dhakka dene ke baad 1 s ke andar seedha, bina oscillation.
