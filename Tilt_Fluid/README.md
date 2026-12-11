**English** | [한국어](README.ko.md)

# Tilt_Fluid — tilt-driven particle fluid

Uses DeskStream's four screens as one long tank and reads the board's tilt from an MPU-6050 to pour about 1000 particles around.

- Tank 584x64 = four 128x64 screens + three 24px gaps between them (about 4mm). Gaps are invisible cells, so a particle disappears for the real distance while crossing.
- Only the gravity component in the screen plane is used. Stand the board up and particles sink; tilt it left or right and they flow that way. Lying flat, they move only as much as you tilt.
- Three modes: **WATER** (FLIP pressure solve, sloshes as one body) · **SAND** (piles on a slope) · **HONEY** (slow and sticky).
- Integer (Q8 fixed-point) math only — the ESP32-C3 has no FPU. Targets 40fps with 4 physics steps per frame (2 for water).
- Water uses FLIP/PIC (Matthias Müller's Ten Minute Physics): particle velocities go to a 4px grid, pressure is solved, and the change comes back.
- OLED contrast is kept low at 10 (less burn-in). With no button press and no tilt change for 5 minutes the screens turn off — tilt or press to wake them (the waking press only wakes).

## Controls (pressing a screen presses its button)

| Screen | Action |
|:--|:--|
| 1 | Cycle mode WATER → SAND → HONEY |
| 2 | Cycle particle count 500 → 1000 → 2000 → 3000 |
| 2 hold | Shake (random velocity to every particle) |
| 3 | Shake (same as holding screen 2) |
| 4 | Pour again (scatter over the whole tank) |
| 4 hold | Tilt calibration — save the current pose as level (`LEVEL SET`) |

Mode, count and the tilt calibration are saved in NVS `tiltfluid`. If particles drift to one side on a flat surface, hold screen 4 to calibrate.

## Wiring

The V2 board has no free GPIO, so the MPU-6050 (address 0x68) uses HW I2C at 400kHz (`kMpuI2cHz`) on **the NeoPixel line and the GPS port RX line**.
Wire: MPU SDA → **GPIO 8** (NeoPixel data line), MPU SCL → **GPIO 20** (GPS port, GPS TX → ESP RX line), VCC 3.3V, GND. Remove the GPS module.
Pins are `kMpuSdaPin`/`kMpuSclPin` in `config.h`. The driver is DeskStreamV2Core `ds::Mpu6050`.

- GPIO 8 is a strapping pin (must be high at boot). The MPU module's (GY-521) pull-up keeps it high, so this is fine.
- If the NeoPixel stays on the SDA line it reads I2C traffic as color data and **may flicker in random colors**. This app does not use the NeoPixel.
- GPIO 21 (BTN3) no longer touches I2C, so screen 3 is used again (shake).

Without an MPU-6050 it runs as a demo: screen 1 shows `DEMO (NO MPU)` at boot, and a virtual gravity turns
in random x/y directions (a new direction and 0.5–1 g strength every 1–5 s) so the water sloshes (`kDemoMinG`, `kDemoHoldMinMs/MaxMs`, `kDemoFollow` in `config.h`). Buttons work as usual.

While running, fps, physics/draw time, raw sensor values and read failures are printed to serial (115200) every 5 seconds.
If the sensor axes don't match the tank, change `kWorldXAxis/Sign` and `kWorldYAxis/Sign` in `config.h`.

## Files

| File | Contents |
|:--|:--|
| `Tilt_Fluid.ino` | Sensor, input, drawing, settings |
| `fluid.h/.cpp` | Simulation (pure C++, no Arduino dependency) |
| `flip.h/.cpp` | Water-mode pressure grid (FLIP) |
| `config.h` | Tank size, counts, per-mode physics, sensor constants |
| `test/` | Host tests (`bash test/run_all.sh`) |

## Build

- Libraries: DeskStreamV2Core (`bash scripts/link-arduino-lib.sh`), U8g2
- Board: `esp32:esp32:nologo_esp32c3_super_mini`, CPU 160MHz, default partition

```bash
arduino-cli compile --fqbn "esp32:esp32:nologo_esp32c3_super_mini:CDCOnBoot=default,CPUFreq=160,PartitionScheme=default" Tilt_Fluid
```

```bash
bash Tilt_Fluid/test/run_all.sh
```
