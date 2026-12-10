**English** | [한국어](README.ko.md)

# Air_Mouse

Hold the board and wave it to move the PC cursor — a BLE HID mouse driven by the MPU-6050 gyro.

- Left/right = yaw around the vertical axis, up/down = pitch. Gravity is tracked, so a twisted grip still moves the cursor level.
- Click shake guard: motion is delayed 50 ms; when a button is pressed or released, unsent motion is dropped and the cursor freezes for 150 ms.
- Drift: gyro calibrated at boot (hold still ~1 s), soft deadzone below 1°/s, and when laid on the desk (still 0.8 s) the cursor stops and gyro bias is re-learned. If it was moved during the boot calibration, screen 4 shows `MOVED` for 5 s — lay it on the desk to re-learn.
- Screen text is portrait (screen 1 end is the top when held).
- Screens turn off after 1 minute without a button press (burn-in). OLED contrast 10.
- Pairing uses its own static random BLE address and its own bond store, so pairing the same PC with Page Turner on the same board does not mix them up. **Upgrading from 0.6.0 or earlier**: remove the old DS Air Mouse on the PC/phone and pair again (address and report map changed in 0.6.1).

| Screen | Normal | Setup |
|:--|:--|:--|
| 1 | Left click (hold to drag) | value − |
| 2 | Right click | value + |
| 3 | Cursor to screen center | next item |
| 4 | Open setup | save & exit |

Setup items: SPEED 1–20 (default 5), ACCEL OFF/LOW/MID/HIGH (default OFF), LEFT / RIGHT monitor (NONE, FHD 1920×1080, 2K 2560×1440, 4K 3840×2160, `V` = portrait; default NONE / FHD), MAIN monitor L/R (default R), ALIGN of the two monitors TOP/MID/BOT (default MID). On a Mac pick the logical ("looks like") resolution. Example: portrait FHD on the left, 2K main on the right → LEFT `FHD V`, RIGHT `2K`, MAIN `R`. Grip is fixed: the screen-1 end points at the PC.

The cursor moves with relative reports, so it can cross between monitors. The device estimates where your hand points on the desktop (the two monitor rectangles); motion toward places the cursor cannot go is not sent but kept in the estimate without limit, so when you come back the cursor waits until it lines up with your hand again. Crossing to the other monitor happens at a height both monitors share. Screen 3 sends one absolute report that puts the cursor at the center of the main monitor and re-syncs the estimate — use it when OS mouse acceleration makes the estimate drift (turning acceleration off helps).

Pair **DS Air Mouse** from Bluetooth settings. Launcher: hold BTN1 while resetting.

## Wiring (V2)

Same wiring as [Tilt_Fluid](../Tilt_Fluid/README.md) and [Tilt_Level](../Tilt_Level/README.md). The V2 board has no free GPIO, so the
MPU-6050 (0x68) uses HW I2C at 400 kHz on **the NeoPixel line and the GPS port RX line**: MPU SDA → **GPIO 8** (NeoPixel data line),
MPU SCL → **GPIO 20** (GPS port, GPS TX → ESP RX line), VCC 3.3V, GND. Remove the GPS module. Pins are `kMpuSdaPin`/`kMpuSclPin` in `config.h`.
GPIO 8 is a strapping pin; the GY-521 pull-up keeps it high at boot. A NeoPixel left on the SDA line may flicker in random colors (this app does not use it).
GPIO 21 (BTN3) does not touch I2C, so screen 3 works as on V1.

> Hardware testing — 0.2.0 moved the cursor up/down inverted; fixed in 0.2.1 (2026-12-06). The BACK grip and other features are not yet confirmed.

## Build

Flash it from the [web flasher](https://worynim.github.io/DeskStream-V2/) (number 14), or install it from the launcher list on the device.
To build it yourself (needs DeskStreamV2Core and U8g2, NimBLE-Arduino 2.x):
`arduino-cli compile --fqbn "esp32:esp32:nologo_esp32c3_super_mini:CDCOnBoot=cdc,CPUFreq=160,PartitionScheme=huge_app" Air_Mouse`. Host tests: `bash test/run_all.sh`.
