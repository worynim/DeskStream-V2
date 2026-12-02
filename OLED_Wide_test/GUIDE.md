**English** | [한국어](GUIDE.ko.md)

# OLED_Wide_test Detailed Guide - v1.4.1 (DeskStream V2)

The detailed companion to the [README](README.md).

## 🚀 Key Features and Performance Optimizations

### 1. Simultaneous 4-bus BitBang I2C
*   The 1.3" modules all use address 0x3C, so the board uses 4 buses that **share one SCL and split only SDA** per screen.
*   With SCL shared, different bits go out on the 4 SDA lines so **all 4 screens are sent at the same time on the same clock** (DeskStreamV2Core).

### 2. Smart Rendering Engine (Smart Flush)
*   **Shadow buffering**: Compares the 512x64 virtual canvas with a separate shadow buffer and sends **only the changed parts (dirty pages)** over I2C.
*   **LovyanGFX + DeskStreamV2Core**: LovyanGFX handles drawing, and DeskStreamV2Core `ds::DisplayCore::pushCanvas()` handles transposition and simultaneous transfer of only changed tiles to the 4 screens.

### 3. Stable Frame Pacing
*   **Target FPS (30 FPS)**: A frame limiter controls speed when there is spare performance, preventing animations from suddenly speeding up or slowing down.
*   **smartDelay**: Keeps the screen update engine running even during pauses, so the real-time FPS stays steady.
*   **FPS interrupt monitoring**: Uses the Ticker library to report the exact real-time FPS to the serial monitor every second.

## 🛠 Hardware
- **MCU**: ESP32-C3 SuperMini
- **Display**: SH1106 128x64 OLED x 4 (address 0x3C)
  - SCL (shared): GPIO 0
  - SDA: OLED1 GPIO 2 / OLED2 GPIO 1 / OLED3 GPIO 10 / OLED4 GPIO 7
- **BTN 1 (GPIO 3)**: Rotate the screen 180 degrees (flip)
- **Buzzer (GPIO 6)**: Input feedback
- Details: root [HARDWARE.md](../HARDWARE.md)

## 📦 Required Libraries
*   **U8g2**: OLED controller initialization and commands (Library Manager)
*   **LovyanGFX**: Fast drawing and virtual canvas (Library Manager)
*   **DeskStreamV2Core**: Repository `libraries/DeskStreamV2Core` — 4-OLED transfer, buttons, buzzer (see the root [README](../README.md#빌드) for how to build)

## 🕹️ Controls and Buttons (Interface)
This project supports real-time settings and haptic-style feedback.

*   **BTN 1 (GPIO 3)**:
    *   **Short press**: Toggle 180-degree screen rotation (flip).
    *   **Smart swap**: When the screen flips, the OLED transfer order is swapped automatically (`1-2-3-4` ↔ `4-3-2-1`) to keep horizontal graphics continuous.
*   **Audio feedback (buzzer)**:
    *   A short 3000Hz beep plays on input.
    *   The setting is saved automatically to non-volatile memory (NVS) and restored after a reboot.

## 📺 Included Demos (Adafruit Style)
- Line drawing animation across the full 512-pixel width
- Rectangle and fill graphics test
- Centered concentric circles and fill test
- Rounded rectangle and triangle demos
- Various font sizes and a 512-pixel-wide scrolling ticker

## ✅ Hardware Check Steps
1. Check the boot bus scan on serial (115200). All 4 buses must show 0x3C as `OK`.
   If one shows `NOT FOUND`, check that bus's wiring and power (SDA, SCL, VCC, GND).
2. Check that the demo runs continuously across the 4 screens and that up/down and left/right are correct. If you use it upside down, switch with BTN 1 (saved).
3. If the image looks **shifted 2 pixels horizontally**, the module controller is not an SH1106 — set `DisplayConfig::colOffset` to 0.
4. If you see noise or corruption, raise `DisplayConfig::halfBitNs` (150 → 250). Also check the `[I2C] 동시 재생 실패` (simultaneous replay failed) log on serial.
