**English** | [한국어](README.ko.md)

# DeskStreamV2Core

A shared Arduino library of common modules for the sub-projects of the DeskStream **V2** board (ESP32-C3 + 1.3" SH1106 128x64 × 4).
It takes DeskStreamCore v0.6.1 from the DeskStream (V1) repository and changes **only the board definition and the display transfer layer** for the V2 hardware.
Display transfer is the simultaneous 4-bus BitBang of `Hangeul_Clock_bitbang_i2c` v1.1.2 (shared SCL + per-screen SDA, capture then replay)
(taken from DeskStreamV3Core v0.7.0, which turned the same circuit into a library, with the screens adjusted to 128x64).
The API (`ds::DisplayCore` and others) is the same as V1.

https://www.youtube.com/playlist?list=PL2He47zwR3XjQv_0kjdzW76SOO_vlLyVU

## Install (once per PC)

```bash
bash scripts/link-arduino-lib.sh
```

This links the repository's `libraries/DeskStreamV2Core` into the `libraries/` folder of your Arduino sketchbook (default `~/Documents/Arduino/libraries`)
as a symbolic link. Both Arduino IDE and arduino-cli find the library through this link.

> Its **name differs** from V1 `DeskStreamCore` and V3 `DeskStreamV3Core`, so the links can live side by side in the sketchbook.
> V2 sketches include `<DeskStreamV2Core.h>`.

## Usage

A sketch (.ino) must include the umbrella header. Arduino IDE finds libraries by the header names at the `src/` root,
so including only a header from a subfolder leaves the library out of the build.

```cpp
#include <DeskStreamV2Core.h>

ds::DisplayCore disp;
ds::Buttons buttons;

void setup() {
    disp.begin();                         // defaults = 150ns half period · U8G2_R2 · column offset from the saved OLED type (SH1106 = 2, SSD1306 = 0)
    buttons.begin();
    buttons.setCallbacks(0, onShort, onLong);
}
void loop() {
    buttons.update();
    disp.screen(0).drawStr(0, 10, "Hello");
    disp.push();                          // only changed pages, sent on all 4 buses at once
}
```

All symbols are in `namespace ds`. Per-project values are passed in the `ds::DisplayConfig`, `ds::WifiConfig`,
`ds::TimeSyncConfig` and `ds::ButtonTiming` structs (display defaults = the values chosen in Hangeul_Clock_bitbang_i2c, others = the values chosen in V1 Hangeul_Clock).
The linker drops the code of modules you don't use.

> Required library: `U8g2` (Arduino Library Manager). The WiFi setup portal is built into this library,
> so WiFiManager is not needed (v0.6.0+).

## Modules

| File | Contents | Origin |
|:--|:--|:--|
| `src/ds_board.h` | V2 pin map (buttons, buzzer, microphone, SCL, per-bus SDA, screen↔bus), OLED address, screen size | root `HARDWARE.md` |
| `src/display/ds_display.*` | **DisplayCore** — 4× U8G2 SH1106 (1KB buffer each), shadow diff, simultaneous 4-bus transfer (sequential fallback on failure), brightness (default 10)/invert/flip, panel power (`setPower`), FPS benchmark | V2 display_manager + V1 |
| `src/display/ds_panel_type.*` | OLED type (SH1106 / SSD1306) — saved in NVS `ds_board`/`oled`, detects the 2-second BTN2+RESET switch. Handled by `DisplayCore::begin()` | new |
| `src/display/ds_screen_sleep.h` | `ds::ScreenSleep` — turn the screens off after N minutes (default 5) without activity; the first input after that only wakes them (use with `DisplayCore::setPower()`) | V1 DeskStreamCore 0.9.0 |
| `src/display/ds_display_config.h` | Display engine settings (rotation, column offset, half period, SCL wait, self-recovery limits) + measurement notes | V2 config.h |
| `src/display/ds_i2c_platform.*` | Shadow buffers, capture then replay, boot bus scan, bus self-recovery | V2 i2c_platform |
| `src/display/ds_bitbang_i2c.*` | Simultaneous 4-bus BitBang driver (direct registers, calibrated NOPs, nibble table) | V2 bitbang_i2c |
| `src/display/ds_bitbang_core.h` | Bit masks, ACK polarity, union of column ranges (pure) | V2 bitbang_i2c_core.h |
| `src/display/ds_frame_diff.h` | Page tile diff (pure, word compare) | V2 frame_diff.h |
| `src/display/ds_canvas.*` | Transposes a 512x64 1bpp canvas into per-screen page buffers (pure) — `DisplayCore::pushCanvas()` | V1 ds_canvas |
| `src/input/ds_buttons.*` | 4-button polling — callbacks (short/long/press/repeat) or event queries | Hangeul_Clock + Universal_Timer |
| `src/input/ds_button_fsm.h` | Button state machine — auto-repeat and stable debounce options (pure) | Hangeul, Universal_Timer, Game_Of_Life |
| `src/sound/ds_buzzer.*` | Non-blocking beeps, melodies, repeating alarm (FreeRTOS timer, callable from any task) | Hangeul_Clock (Universal_Timer v1.2.0+ uses its own `BellBuzzer` for duty decay) |
| `src/net/ds_wifi.*` | Non-blocking connect to the saved AP (retries, then offline) → **built-in setup portal** when no AP is saved (open AP, captive DNS, SSID list) → reconnect on drop | Hangeul_Clock v2.10.0 + own portal |
| `src/net/ds_wifi_portal_util.*` | Portal input validation (SSID and password length), HTML escaping (pure) | new |
| `src/net/ds_time_sync.*` | NTP resync supervision, drift logging (replaces `sntp_sync_time`) | Hangeul_Clock v2.10.0 |
| `src/net/ds_time_sync_policy.h` | NTP resync timing and 1-second render trigger rules (pure) | Hangeul_Clock v2.10.0 |
| `src/net/ds_tz_util.*` | POSIX TZ string whitelist validation (pure) | Hangeul_Clock v2.10.0 |
| `src/net/ds_web_config.*` | Field-table based `GET/POST /api/config` + `jsonEscape` | Hangeul and Chinese_Clock web_manager |
| `src/store/ds_config.*` | Field-table based NVS load, validation, deferred save, migration hook | Hangeul_Clock config_manager |
| `src/sensor/ds_mpu6050.*` | `ds::Mpu6050` — shared MPU-6050 driver (creates the sensor's own HW I2C bus and attaches the device once), gyro calibration, DMP | V1 DeskStreamCore 0.9.0 (V2 bus) |
| `src/sys/ds_ble_bonds.*`, `ds_ble_bond_policy.h` | `ds::selectBleBondStore()` — per-app NimBLE bond store (other apps' bonds backed up in NVS), `ds::bleStaticRandomAddr()` per-app static random address | V1 DeskStreamCore 0.8.0 |
| `src/util/ds_json_lite.*` | Flat JSON key-value parser (pure) | new (replaces parseVal) |
| `src/util/ds_logger.*` | Boot log (serial + 4 lines on one OLED) | Hangeul_Clock v2.10.0 |
| `src/util/ds_utf8.h` | UTF-8 leading byte length (pure) | Hangeul_Clock v2.10.0 |

Sketches using it: OLED_Wide_test (v1.4.0+), Game_Of_Life (v1.2.0+), Universal_Timer (v1.3.0+), Hangeul_Clock (v2.12.0+), ENG_Clock (v1.2.0+), Chinese_Clock (v1.2.0+), World_Clock (v0.2.0+), Smart_Info_Station (v2.11.0+), Stats_Monitor (v1.7.0+), Screen_To_OLEDs (firmware v2.4.0+), Agent_Monitor (firmware v0.8.0+), DS_DECK (v1.7.0+), Sound_Visualizer_4_OLEDs (v3.7.0+, uses the v0.8.0 microphone constants), Wireless_Analyzer (v0.6.0+), Page_Turner (v1.2.0+), Tune_Tempo (v0.2.0+, uses the microphone constants), Desk_Runner (v0.6.0+, own synthesizer for the buzzer), Tilt_Fluid (v0.2.0+), Tilt_Level (v0.2.0+), Morse_Trainer (v0.3.0+), Air_Mouse (v0.2.0+).

## Tests

Pure modules with no Arduino dependency are verified on the host (g++).

```bash
bash libraries/DeskStreamV2Core/test/run_all.sh
```

| File | Contents |
|:--|:--|
| `test/test_tz_util.cpp` | POSIX TZ whitelist validation |
| `test/test_utf8_len.cpp` | UTF-8 leading byte detection (4-byte misdetection regression, including Hangul and Hanzi) |
| `test/test_time_sync_policy.cpp` | NTP resync policy, 1-second render trigger, millis wraparound |
| `test/test_json_lite.cpp` | JSON key-value parser (key offset bug regression, keys inside strings, rejecting escapes and truncation) |
| `test/test_ble_bond.cpp` | Bond store swap decision (owner mark, interrupted swap, older boards), static random address rules |
| `test/test_screen_sleep.cpp` | Screen auto-off timing, first input after off only wakes, keepOn, millis wraparound |
| `test/test_wifi_portal.cpp` | Boot connection step (offline instead of the portal when an AP is saved), portal SSID and password validation, SSID HTML escaping (prevents script injection) |
| `test/test_canvas.cpp` | 512x64 canvas transposition coordinates, screen boundaries, full-pixel round trip of random patterns |
| `test/test_bitbang_core.cpp` | BitBang bit order (MSB first), nibble table, ACK polarity, union of column ranges (V2) |
| `test/test_frame_diff.cpp` | Page tile diff ranges, shadow update matches a byte loop (V2) |
| `test/test_button_fsm.cpp` | Button short/long boundary, bounce, millis wraparound, auto-repeat, LONG\|REPEAT together, stable debounce |

## Rules

- The library cannot see a sketch's `config.h`, so per-project values are passed in config structs, not macros.
- After changing the library, rebuild every sketch that already uses it.
- Raise the `version` in `library.properties` and `DS_CORE_VERSION` in `DeskStreamV2Core.h` together. Record changes in [RELEASE_NOTES.md](./RELEASE_NOTES.md).
