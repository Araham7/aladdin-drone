# T09 – Failsafe

**Main firmware** se. Propeller UTAAR ke (pehle do steps), phir stand par.

## Test A – zameen par (props OFF)

1. ARM karo, throttle neeche hi rakho.
2. Remote band karo.
3. **PASS:** 0.5 s me motors band (disarm), drone buzzer tez bajta hai, remote ka buzzer bhi.

## Test B – "udte hue" (props OFF, throttle upar)

1. ARM, throttle ~1400.
2. Remote band karo.
3. **PASS:** motors `hover - 50` par chalte rahen (LAND), LED tez blink, 15 s baad disarm.
4. Beech me remote ON karo (ARM switch ON) → control wapas.

## Test C – stand par (props ON, rod par)

Test B jaisa, lekin dhyan se: drone seedha rehna chahiye (ANGLE mode force hota hai).

## Har flight se pehle

Zameen par ARM → remote band → motors band hone chahiye. 10 second ka test.
