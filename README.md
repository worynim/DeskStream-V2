**English** | [한국어](README.ko.md)

# 🖥️ DeskStream V2: ESP32-C3 4-OLED (1.3") Board

DeskStream V2 is a board with an ESP32-C3 SuperMini and **four 1.3" SH1106 128x64 OLEDs** (512x64 when placed side by side).
The 1.3" modules cannot change their I2C address, so they are driven by **4-bus BitBang I2C** that shares one SCL and splits only SDA per screen.
It keeps the structure of the DeskStream (V1) repository (a shared library + one sketch folder per project)
and moves the projects to the V2 hardware one by one.

## 🛠️ Hardware
- **MCU**: ESP32-C3 SuperMini (`esp32:esp32:nologo_esp32c3_super_mini`)
- **Display**: 1.3" SH1106 128x64 OLED × 4 (address 0x3C, fixed) — SSD1306 modules are supported too (hold BTN2 and press RESET, keep holding 2 seconds → switches and saves the type)
- **I2C**: 4-bus BitBang — shared SCL GPIO 0, SDA GPIO 2 / 1 / 10 / 7 (OLED1~4)
- **Buttons**: GPIO 3 / 5 / 21 / 9 (BTN1~4)
- **Buzzer**: GPIO 6 · **MIC**: GPIO 4 · **NeoPixel**: GPIO 8 · **GPS**: RX 20 / TX 21
- Details: [HARDWARE.md](./HARDWARE.md) (Korean)

> 🌐 **Web flasher**: [https://worynim.github.io/DeskStream-V2/](https://worynim.github.io/DeskStream-V2/) — flash any project to a V2 board connected over USB, right from the browser. ([How to use](#-web-flasher) · [Source](./web/))

## 📁 Projects
| Project | Version | Status |
|:--|:--|:--|
| [OLED_Wide_test](./OLED_Wide_test/) — 512x64 ultra-wide display test | v1.4.1 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Game_Of_Life](./Game_Of_Life/) — 512x64 Game of Life | v1.2.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Universal_Timer](./Universal_Timer/) — 4-OLED universal timer | v1.4.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-19) |
| [Hangeul_Clock](./Hangeul_Clock/) — Korean word clock with high-quality fonts | v2.12.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [ENG_Clock](./ENG_Clock/) — English word clock with high-quality fonts | v1.2.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Chinese_Clock](./Chinese_Clock/) — Chinese word clock with high-quality fonts | v1.2.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [World_Clock](./World_Clock/) — four-city world clock | v0.2.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Smart_Info_Station](./Smart_Info_Station/) — smart info station | v2.14.1 | Uses DeskStreamV2Core · V1 2.14.1 applied, hardware check pending (2.11.0 checked 2026-11-17) |
| [Stats_Monitor](./Stats_Monitor/) — PC system stats monitor (BLE) | firmware v1.7.0 · PC v2.5.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Screen_To_OLEDs](./Screen_To_OLEDs/) — live screen streamer (WiFi UDP) | firmware v2.4.0 · PC v2.4.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Agent_Monitor](./Agent_Monitor/) — AI coding agent monitor (USB·BLE) | firmware v0.8.1 · PC v0.8.6 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [DS_DECK](./DS_DECK/) — programmable macro pad (BLE HID) | v1.7.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Sound_Visualizer_4_OLEDs](./Sound_Visualizer_4_OLEDs/) — audio spectrum visualizer (MIC) | v3.7.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Wireless_Analyzer](./Wireless_Analyzer/) — 2.4GHz wireless environment analyzer | v0.6.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-17) |
| [Page_Turner](./Page_Turner/) — BLE page turner (web novels, webtoons, Shorts) | v1.2.0 | Uses DeskStreamV2Core · checked on hardware (2026-11-20) |
| [Air_Mouse](./Air_Mouse/) — air mouse: wave the board to move the cursor, BLE HID (MPU-6050, SDA 8 / SCL 20) | v0.5.0 | Uses DeskStreamV2Core · hardware testing (vertical direction fixed in 0.2.1; dual-monitor relative cursor with position estimate in 0.5.0 pending) |
| [Tune_Tempo](./Tune_Tempo/) — tuner & metronome (MIC) | v0.2.0 | Uses DeskStreamV2Core · hardware check pending |
| [Desk_Runner](./Desk_Runner/) — one-button runner game (chiptune) | v0.6.0 | Uses DeskStreamV2Core · hardware check pending |
| [Tilt_Fluid](./Tilt_Fluid/) — tilt-driven particle fluid (MPU-6050, SDA 8 / SCL 20) | v0.2.1 | Uses DeskStreamV2Core · hardware check pending |
| [Tilt_Level](./Tilt_Level/) — spirit level: bar vial standing up, round bubble lying flat, DMP (MPU-6050, SDA 8 / SCL 20) | v0.3.1 | Uses DeskStreamV2Core · hardware testing (BTN4 short press did nothing → hint added in 0.3.1, 2026-12-06) |
| [Morse_Trainer](./Morse_Trainer/) — Morse code practice key: letters and words (5 levels) | v0.4.1 | Uses DeskStreamV2Core · hardware check pending |

"Hardware check pending" will be checked once the V2 PCB arrives. Builds and host tests pass.

Still to move from V1: GPS_DASH (needs a design for sharing GPS TX with BTN3 — after the hardware is ready).

### Syncing V1 changes
When V1 changes, find and apply the changes after the base commit in [V1_SYNC.md](./V1_SYNC.md) (in Claude Code, `/sync-v1`).

```bash
bash scripts/v1-sync.sh                    # list V1 commits to apply and the changed folders by category
```

```bash
bash scripts/v1-sync.sh apply <app-folder> # 3-way apply that app's V1 changes (overlaps are marked as conflicts)
```

## 🌐 Web Flasher

**https://worynim.github.io/DeskStream-V2/** — flash 22 projects to a V2 board from desktop Chrome/Edge or Android Chrome 148+ (USB OTG).
It is the V1 web flasher with only the V2 apps and address changed — usage is the same as the V1 [README web flasher section](https://github.com/worynim/DeskStream#readme).
The numbers on the project cards and in the launcher list (`01`~) are the same as V1 (`order` in `firmware/projects.json`, launcher `00`). Numbers of projects that V2 does not have are left empty.

- A normal flash keeps NVS (WiFi, settings); use "Erase all" when needed. SHA-256 (download) and MD5 (after writing) are verified, then the board reboots.
- Use only this address for V2 boards so firmware for V1 boards (0.96" SSD1306) never gets mixed in. GPS_DASH is not on the list until it is moved to V2.
- PC client downloads (Stats_Monitor, Screen_To_OLEDs, Agent_Monitor) point to the V1 repository's Releases, since they are the same programs as V1.

### 🚀 Launcher (esp-launcher)

A launcher that lets you switch projects on the board without a PC. The launcher goes into the factory partition and the chosen project into the app partition (ota_0).

1. In the web flasher, choose **Launcher (esp-launcher)** and flash it once. The current app is erased; Wi-Fi settings and fonts (LittleFS) are kept.
2. On the launcher's **Wi-Fi** screen, scan the QR code with your phone to open the setup portal and save an AP (it uses the same storage as the apps, so apps use it too).
3. In **Firmware**, download the list ([`firmware/manifest.launcher.json`](./firmware/manifest.launcher.json)), pick a project and install it — the board reboots into that app.
4. To return to the launcher, unplug USB, then **plug USB back in while holding BTN1 (GPIO 3)** (or hold BTN1 and press and release RESET), and keep holding BTN1 for **2 more seconds**. The RESET button is not reachable once the board is in a case, so power it up by plugging in USB.
5. When a new launcher is released, update it on the device from the launcher's **Info → Update** (installed apps are erased, so reinstall them).

- In the launcher's list screens (Firmware, etc.) the four buttons are **Prev · Next · Select · Back**. Holding Prev or Next keeps scrolling after 0.4 s and speeds up (launcher 0.4.1). The main menu has one item per panel; press the button below it to enter.
- If you flash another project with the web flasher onto a board that has the launcher, it installs **only the app** into ota_0 and **keeps the launcher**. To remove the launcher, flash with **Erase all** turned on.
- Step 4 above is the only way into the launcher. Apps do not go to the launcher from a button (DeskStreamV2Core's `ds::returnToLauncher()` is not wired to buttons).
- The launcher source is in the separate `esp-launcher` repository (V2 board ID `deskstream_v2_c3`). The release is a bundle exported with `tools/mkbundle.py deskstream_v2_c3 <DeskStream_V2>/firmware/Launcher`.

### Related files

| Item | Link |
|---|---|
| Web flasher app (Vite + TypeScript + esptool-js) · release notes | [`web/`](./web/) · [`web/RELEASE_NOTES.md`](./web/RELEASE_NOTES.md) |
| Firmware collection and manifest generation script | [`tools/collect-firmware.mjs`](./tools/collect-firmware.mjs) |
| Project display metadata (name, version, icon, description, number) | [`firmware/projects.json`](./firmware/projects.json) |
| Released firmware list, offsets, SHA-256 / list for the launcher (generated) | [`firmware/manifest.json`](./firmware/manifest.json) · [`firmware/manifest.launcher.json`](./firmware/manifest.launcher.json) |
| PC clients shown in the web flasher | [`firmware/clients.json`](./firmware/clients.json) |
| GitHub Pages deploy workflow | [`.github/workflows/deploy-web.yml`](./.github/workflows/deploy-web.yml) |

### Updating firmware

1. Export-build the app — Arduino IDE `Sketch → Export Compiled Binary`, or arduino-cli with the same result (apps with a `partitions.csv` use `:PartitionScheme=huge_app`):

   ```bash
   arduino-cli compile --fqbn esp32:esp32:nologo_esp32c3_super_mini --build-path <temp folder outside the repo> --export-binaries <sketch-folder>
   ```

2. Run the collection script from the repository root to update `firmware/<project>/`, `firmware/manifest.json` and `manifest.launcher.json`.
   A full run skips projects without a local `build/` export and removes them from the manifest, so run it only on a PC that has every export, then check `git status`.

   ```bash
   node tools/collect-firmware.mjs
   ```

3. Commit the `firmware/` changes and push to `main` → GitHub Actions builds and deploys the web flasher.

- Local preview: `cd web && npm install && npm run dev` → http://localhost:5173/DeskStream-V2/
- First time only: set the repository's **Settings → Pages → Source** to **GitHub Actions**.

## 📚 Shared Library
- [libraries/DeskStreamV2Core](./libraries/DeskStreamV2Core/) (v0.10.1) — display engine (simultaneous 4-bus BitBang), buttons, buzzer, WiFi, NTP, settings storage.
  Same API as V1 `DeskStreamCore` (`namespace ds`); only the board definition and display transfer layer are for V2.
  Its name differs, so it can sit in the sketchbook next to the V1 and V3 libraries — sketches use `#include <DeskStreamV2Core.h>`.
- Before creating a new project or moving a V1 project, read [AI_GUIDE.md](./AI_GUIDE.md) first (Korean).

## Build
External libraries needed: **U8g2**, and **LovyanGFX** (for projects that use the canvas) — Arduino Library Manager.

The first time, link the library into your sketchbook (`~/Documents/Arduino/libraries`) with a symbolic link (once per PC).

```bash
bash scripts/link-arduino-lib.sh
```

```bash
arduino-cli compile --fqbn esp32:esp32:nologo_esp32c3_super_mini OLED_Wide_test
```

- Keep the build option **USB CDC On Boot = Enabled** (board default). If it is off, `Serial` goes to UART0 (GPIO 20/21) and collides with the BTN3 and GPS lines.

## 🧪 Tests
```bash
bash libraries/DeskStreamV2Core/test/run_all.sh
```

## 📜 License

| Scope | License | File |
|---|---|---|
| Hardware design ([`HARDWARE.md`](./HARDWARE.md)) | CERN-OHL-S-2.0 | [`LICENSE-HARDWARE`](./LICENSE-HARDWARE) |
| Software (firmware, the DeskStreamV2Core library, PC clients, the web flasher, scripts, and everything else) | MIT | [`LICENSE`](./LICENSE) |
