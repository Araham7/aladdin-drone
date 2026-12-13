# Troubleshooting

[← Guides](README.md)

## Flight controller

| Problem | Likely cause | Fix |
|---|---|---|
| Error LED at boot, won't arm (NO_IMU) | ICM-20948 not found | Run T01b. WHO_AM_I `0x00` / `0xFF` → check MISO, CS, VIN, GND; keep SPI wires under 10 cm |
| Flips over on takeoff | Motor order / direction / props wrong, or IMU orientation | Redo [T05 + T07](testing.md); check `IMU_ALIGN` ("A G" X arrow to the front) |
| Drifts to one side | ACC calibration, centre of gravity | Calibrate ACC on a level surface, centre the battery |
| Shakes in the air | P / D too high, vibration | [PID tuning](pid-tuning.md), balance props, soft-mount the IMU |
| Keeps spinning in yaw | Wrong props, yaw direction | Check CW/CCW props, `YAW_DIRECTION` |
| Won't arm | An arming check fails | App: `MSP_STATUS` flags / custom MSP 54 (arm-block), or `blk` in `FC_DEBUG` |
| ESCs keep beeping, motors don't spin | No signal / not calibrated | Common GND between ESC and FC, then [ESC calibration](calibration.md) |
| Motors don't start together | ESCs calibrated separately | Calibrate all ESCs together (T04) |
| ESP32 resets in flight | Brownout | Better buck converter, capacitors, check the BEC |
| Loop time above 2 ms | Blocking code in the flight task | Remove Serial prints / NVS writes from the flight task |
| App won't connect | Link / baud / pairing | T06; USB 115200; pair Bluetooth "ESP32_FC" |
| Remote link keeps dropping | Antenna near props/carbon, power noise | Antenna outside the frame, nRF adapter + capacitors |
| No GPS fix | Indoors, interference | 5 min outdoors; keep GPS away from the ESP32 and nRF24 |
| Wrong compass heading | Power wires nearby, not calibrated, SDA/SCL not connected | Taller mast, calibrate outdoors, run T11 |

## Transmitter

| Problem | Likely cause | Fix |
|---|---|---|
| Upload fails | Something on a boot pin, or missing driver | Keep GPIO 0/2/12/15 free; install CP2102/CH340 driver; hold BOOT while uploading |
| `nRF24 NOT FOUND` | SPI wiring or power | Check 18/19/23/5/4; use the adapter board |
| Link 30–70% on the table | PA+LNA saturates at close range | Use `RF24_PA_LOW`, keep modules 1–2 m apart |
| Link drops sometimes | Power noise | 100 µF + 100 nF across nRF VCC–GND, thick GND |
| Short range outdoors | PA level low, antenna bent | `RF24_PA_HIGH`, antenna vertical, away from metal |
| Stick doesn't return to 1500 | Old calibration | Boot holding BTN1 and recalibrate |
| Values jitter | ADC noise | 100 nF wiper–GND, raise `DEADBAND_US`, lower `EMA_ALPHA` |
| One axis reversed | Pot mounted the other way | Set `REV_xxx = true` in `config.h` |
| Two axes swapped | Wiper on the wrong pin | Swap wires (THR 34, YAW 35, PIT 32, ROL 33) |
| OLED blank | Address / driver | Run T04; check SH1106 vs SSD1306 setting |
| ESP32 keeps resetting | Weak supply (brownout) | Boost converter at 5.0 V, charged battery, thick wires |
| Receiver `bad` count rising | Different `protocol.h` files | Use the exact same `protocol.h` on both sides |
| Always "NOT SAFE" | ARM switch reversed or throttle calibration wrong | Check ARM with T02, recalibrate |

Still stuck? See the [FAQ](faq.md) or open an issue on GitHub.
