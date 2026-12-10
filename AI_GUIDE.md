# AI 작업 가이드 — DeskStream V2 새 프로젝트와 DeskStreamV2Core

이 문서는 DeskStream V2 저장소에서 **새 서브 프로젝트를 만들거나 기존 프로젝트를 고치는 AI**가 먼저 읽는 안내서다.
핵심은 하나다: **화면 전송·버튼·부저·WiFi·NTP·설정 저장·웹 설정 API는 직접 만들지 말고 `libraries/DeskStreamV2Core`를 쓴다.**
예전에는 프로젝트마다 이 코드를 복사해 써서 버전이 어긋났다. 그 상태로 되돌리지 않는 것이 이 문서의 목적이다.

- 라이브러리 원본: [`libraries/DeskStreamV2Core/`](./libraries/DeskStreamV2Core/) (README·RELEASE_NOTES 참조)
- 하드웨어: [`HARDWARE.md`](./HARDWARE.md) — ESP32-C3 SuperMini, 1.3" SH1106 128x64 × 4(4버스 BitBang), 버튼 4개, 부저, MIC, NeoPixel, GPS
- 이 저장소는 DeskStream(V1) 저장소의 프로젝트를 V2 보드로 하나씩 옮기는 중이다. API는 V1 `DeskStreamCore`와 같고
  (`namespace ds`), **보드 정의와 화면 전송 계층만** 다르다. 옮겨 온 프로젝트 목록은 루트 [`README.md`](./README.md).
- 사용 예(옮겨 온 프로젝트): `OLED_Wide_test`(512x64 LovyanGFX 캔버스), `Game_Of_Life`(버퍼 직접 쓰기·누름 즉시 반응),
  `Universal_Timer`(이벤트 조회·자동 반복), `Hangeul_Clock`(전 모듈 — WiFi·NTP·설정 저장·웹 설정),
  `Desk_Runner`(화면 3개 표시 + 화면 1개 버튼, 부저 칩튠 신디사이저), `Morse_Trainer`(화면 하나를 키로, 핀 직접 읽기),
  `Tune_Tempo`(마이크 ADC continuous — `ds::kMicAdcChannel`), `Tilt_Fluid`(MPU-6050을 GPS 포트 HW I2C로),
  `Tilt_Level`(같은 MPU-6050 배선 + DMP 펌웨어 올리기·읽기·시작 때 자이로 오프셋, 180° 돌려 두 번 재는 보정·NVS 저장, 세움/눕힘 자세 자동 인식),
  `Air_Mouse`(같은 MPU-6050 배선 + NimBLE HID 마우스(상대·절대 리포트), 중력 추적 요·피치, 클릭 흔들림 막기 지연 버퍼)

---

## 1. 반드시 지킬 규칙

1. **라이브러리 기능을 스케치에 복사하지 않는다.** 필요한 기능이 없거나 부족하면 라이브러리를 확장한다 (§7).
2. 스케치(.ino)는 **`#include <DeskStreamV2Core.h>`** 를 반드시 넣는다. 하위 헤더(`display/ds_display.h` 등)만
   include 하면 Arduino IDE가 라이브러리를 빌드에 넣지 않는다.
3. 모든 심볼은 `namespace ds` 안에 있다. 핀 번호를 다시 `#define` 하지 않는다 — `ds_board.h` 상수를 쓴다.
4. **화면은 `display.push()`로만 보낸다.** U8g2의 `sendBuffer()`/`updateDisplayArea()`를 직접 부르면 셰도 버퍼와
   실제 화면이 어긋난다.
5. `DisplayCore`, `TimeSync`는 **보드당 하나만** 만든다 (내부에서 정적 포인터로 콜백을 연결한다).
6. 라이브러리가 `sntp_sync_time()`을 대체한다. 스케치에서 같은 함수를 또 정의하지 않는다.
7. 웹 페이지나 설정 키를 바꾸면 기존 기기의 **NVS 키·타입을 그대로** 유지한다 (바꾸면 저장값이 사라진다).
8. 요청 범위 밖 코드는 고치지 않고, 커밋·푸시는 사용자가 지시할 때만 한다 (사용자 전역 규칙).
9. **GPIO 0~10, 20, 21을 전부 쓴다 — 빈 핀이 없다.** V1 코드를 옮길 때 핀을 직접 쓰는 곳을 반드시 확인한다
   (예: V1의 `analogRead(0)`·`ADC_CHANNEL_0` — V2에서 GPIO 0은 OLED 공유 SCL이다. MIC는 `ds::kMicPin`(GPIO 4) = `ADC_UNIT_1`/`ds::kMicAdcChannel`(4)).
10. **BTN3(GPIO 21)은 GPS RX(ESP TX)와 선을 공유한다.** GPS에 설정을 보낼 때만 잠시 UART TX로 쓰고 다시 `INPUT_PULLUP`으로
    되돌리며, 그동안 버튼 처리를 멈춘다. 빌드 옵션 **USB CDC On Boot = Enabled**를 유지한다 — 꺼지면 `Serial`이
    UART0(20/21)로 나가 BTN3·GPS 선과 충돌한다.

---

## 2. 빌드 환경

```bash
bash scripts/link-arduino-lib.sh        # PC마다 1회 — 스케치북 libraries/에 심볼릭 링크
```

- 필요한 외부 라이브러리: **U8g2** (WiFi 설정 포털은 라이브러리에 내장 — WiFiManager 불필요)
- 보드: `esp32:esp32:nologo_esp32c3_super_mini`, CPU 160MHz, USB CDC On Boot = Enabled(보드 기본값)
- **파티션을 바꾸지 않는다.** 스케치 폴더에 `partitions.csv`가 없는 프로젝트는 `PartitionScheme=default`로 빌드·업로드한다.
  `huge_app` 스킴을 그대로 올리면 spiffs 위치가 달라져 보드에 저장된 시계 폰트(LittleFS)를 못 쓰게 된다.
- 앱이 1.25MB를 넘을 수 있으면 스케치 폴더에 **DeskStream 공통 `partitions.csv`** 를 복사하고(V1 저장소 `ENG_Clock/partitions.csv`와 같은 파일)
  IDE에서 `Partition Scheme = Huge APP`를 고른다. app0 2.5MB, spiffs는 `default`와 같은 `0x290000`이라
  다른 프로젝트로 바꿔 올려도 LittleFS 데이터(폰트·설정 파일)가 보존된다.
- **실제 앱 크기 상한은 1.5MB(1,572,864 B)다.** 런처가 설치된 보드에서는 앱이 런처 파티션 표(`ds4m-v1`)의 `ota_0`
  (0x110000, 0x180000 = 1.5MB)에 들어가고, 웹 플래셔도 그보다 큰 앱을 거부한다. Huge APP의 2.5MB는 런처가 없는 보드에서만 쓸 수 있는 여유로 본다.

```bash
arduino-cli compile --fqbn "esp32:esp32:nologo_esp32c3_super_mini" --build-path <저장소 밖 임시 폴더> <스케치폴더>
```

빌드 산출물로 수정 확인을 할 때는 `--build-path`를 저장소 밖(임시 폴더)으로 준다. 스케치의 `build/`는
사용자가 Arduino IDE에서 내보낸 **Export 결과**를 두는 곳이라 덮어쓰지 않는다 (git에는 올라가지 않는다).

---

## 3. 보드 상수 (`ds_board.h`)

| 상수 | 값 | 비고 |
|:--|:--|:--|
| `ds::kButtonPins[4]` | `{3, 5, 21, 9}` | BTN1~BTN4, INPUT_PULLUP (LOW = 눌림). BTN3 = GPS 공유, BTN4 = BOOT 스트래핑 |
| `ds::kBuzzerPin` | `6` | 패시브 부저 |
| `ds::kMicPin`, `ds::kMicAdcChannel` | `4`, `4` | 아날로그 마이크 — ADC1_CH4 (`ADC_UNIT_1`). ADC2는 continuous 모드 미지원 |
| `ds::kSclPin` | `0` | 4버스 공유 클럭 |
| `ds::kBusSdaPins[4]` | `{2, 1, 10, 7}` | 버스 번호 → SDA 핀 (물리 OLED1~4) |
| `ds::kBusOfScreen[4]` | `{0, 1, 2, 3}` | 화면 번호 → 버스 번호 (화면 0~3 = 왼쪽부터 OLED1~4). 화면 순서는 핀 배열이 아니라 이 표로 바꾼다 |
| `ds::kOledAddr` | `0x3C` | 4화면 공통 (V1은 배열 — V2는 값 하나) |
| `ds::kNumScreens`, `kScreenWidth`, `kScreenHeight` | `4`, `128`, `64` | `kScreenBufBytes` = 1024 |

V1에 있던 `kHwSdaPin`·`kHwSclPin`·`kSwSdaPin`·`kSwSclPin`은 없다. NeoPixel(8)·GPS(20/21) 핀은 아직 상수로 두지 않았다 —
그 장치를 쓰는 프로젝트를 옮길 때 `ds_board.h`에 추가한다.

### 3.1 하드웨어로 설계할 때 알아야 할 것 (V1 AI_GUIDE §3.1을 V2에 맞춤)

- **화면을 누르면 그 아래 버튼이 눌린다.** 버튼 인덱스 i가 화면 i다 (BTN1 = 화면 1 = `buttons` 인덱스 0, 화면 순서는 왼쪽부터).
  사용자 안내 문구는 "BTNn"보다 "화면 n을 누르기"로 쓴다.
  - 누르는 동안 손가락이 그 화면을 가린다. 누르는 화면에는 꼭 봐야 하는 정보를 두지 않는다.
  - 계속 눌러야 하는 게임·키 입력은 **화면 3개를 표시용, 화면 1개를 버튼 전용**으로 나눈다 (V1 Desk_Runner 점프, Morse_Trainer 키).
    지금 눌려 있는지가 필요하면 `buttons.isPressed(i)`를 쓴다.
  - **화면 3(BTN3, GPIO 21)은 GPS와 선을 공유한다** (§1 10번). GPS를 쓰는 앱에서는 화면 3을 계속 누르는 입력으로 쓰지 않는다.
- **화면 사이에는 베젤 틈이 있다.** 물체가 화면을 건너가는 움직임은 틈을 보이지 않는 칸으로 넣은 월드 좌표에서 계산해야 자연스럽다.
  V1은 0.96" 기준 4mm ≈ 24px(`kBezelGapPx = 24`)였다. V2는 1.3" 모듈이라 픽셀 간격이 달라 같은 값이 맞지 않을 수 있으니 실기에서 맞춘다.
  `pushCanvas()`의 512x64 캔버스는 틈이 없는 좌표라 정지 그래픽·텍스트에 맞는다.
- **밝기는 낮게(약 10) 쓴다.** OLED 번인을 줄이기 위해서다. 같은 픽셀이 오래 켜져 있는 정지 화면은 피한다.
- **V2에는 빈 GPIO가 없다** (§1 9번). 마이크는 GPIO 4(`ds::kMicAdcChannel`), NeoPixel은 GPIO 8, GPS는 20/21(BTN3 공유)이다.
  V1처럼 센서용 HW I2C 버스가 따로 없다. I2C 센서는 **SDA → GPIO 8(NeoPixel 선), SCL → GPIO 20(GPS 포트 RX 선)** 에 HW I2C로 붙인다
  — Tilt_Fluid·Tilt_Level·Air_Mouse의 MPU-6050(0x68), 400kHz (`driver/i2c_master.h`, `Tilt_Fluid/mpu6050.cpp`). GPS 모듈은 뺀다.
  GPIO 8은 스트래핑 핀(부팅 때 High)이라 센서 모듈 풀업에 기대고, 같은 선의 NeoPixel은 I2C 신호에 깜빡일 수 있어 그 앱에서는 쓰지 않는다.
  BTN3(GPIO 21)은 I2C와 무관해 그대로 쓴다.
  새 모듈을 쓰면 프로젝트 README·projects.json `note`에 배선(핀·주소)을 적는다.

---

## 4. 최소 스케치 템플릿

```cpp
#include <Arduino.h>
#include <DeskStreamV2Core.h>

static ds::DisplayCore display;
static ds::Buttons buttons;
static ds::Buzzer buzzer;

static const ds::Note STARTUP[] = {{2093, 100, 20}, {2637, 100, 20}, {3136, 100, 20}, {4186, 100, 20}};
static int counter = 0;

static void onShort0() { buzzer.beep(50, 3000); counter++; }
static void onLong0()  { buzzer.beep(150, 2000); counter = 0; }

void setup() {
    Serial.begin(115200);
#if ARDUINO_USB_CDC_ON_BOOT
    Serial.setTxTimeoutMs(0);          // 시리얼 모니터를 안 열어도 loop()가 멈추지 않게
#endif
    display.begin();                   // 기본값 = 반주기 150ns·U8G2_R2(정방향)·열 보정 U8g2 기본(SH1106 = 2)
    buttons.begin();                   // 짧게 > 50ms, 길게 > 1000ms
    buttons.setCallbacks(0, onShort0, onLong0);
    buzzer.begin();
    buzzer.playMelody(STARTUP, 4);     // 비차단
}

void loop() {
    buttons.update();                  // 매 루프 호출 (폴링)
    static int shown = -1;
    if (counter != shown) {            // 바뀌었을 때만 그린다
        shown = counter;
        for (int i = 0; i < ds::kNumScreens; i++) {
            U8G2& u = display.screen(i);
            u.clearBuffer();
            u.setFont(u8g2_font_logisoso32_tr);
            u.setCursor(10, 50);
            u.print(counter + i);
        }
        display.push();                // 바뀐 타일만 4버스 동시 전송
    }
}
```

---

## 5. 모듈별 사용법과 주의점

### 5.1 화면 — `ds::DisplayCore`

| API | 설명 |
|:--|:--|
| `begin(cfg = DisplayConfig())` | 버스 스캔(시리얼에 4버스 0x3C 응답 보고)·BitBang 드라이버·U8G2 4개 초기화 후 화면을 지운다 |
| `screen(i)` / `screens()` | `U8G2&` / `U8G2**` — 화면마다 **독립 1KB 버퍼**(U8g2 공유 버퍼 문제 해결됨) |
| `push()` | 셰도와 비교해 바뀐 타일만 전송. 4버스에 같은 클럭으로 **동시에** 보내고, 함수 안에서 끝난다(동기) |
| `clearAll()` | 4화면을 지우고 셰도를 무효화해 **전 화면 강제 재전송** (잔상 제거용) |
| `invalidate(i)` | 화면 i를 다음 `push()`에서 통째로 다시 보낸다 |
| `setBrightness(0~255)`, `setInversion(bool)`, `setFlip(bool)` | 4화면 동시 적용 |
| `runFpsBenchmark(frames, showMs)` | 풀 프레임 FPS 측정 (부팅 중에만, 안 부르면 링커가 제거) |

- **방향**: `U8G2_R2` + `setFlip(false)`가 이 보드의 정방향이다 (기본값, V1과 같음 — 2026-11-17 실기 확인).
  `setFlip(true)`는 180° 뒤집는다. 화면 0~3은 왼쪽부터 OLED1~4다.
- **버퍼에 직접 쓰는 경우**(`getBufferPtr()`에 비트맵을 memcpy): 소프트웨어 회전이 적용되지 않으므로
  `cfg.rotation = U8G2_R0`으로 두고 필요하면 `setFlip(true)`로 뒤집는다 (Game_Of_Life 방식).
- 좌우/상하 미러 같은 4가지 반전이 필요하면 `display.screen(i).sendF("c", seg)` / `sendF("c", com)`으로 패널 명령을
  직접 보낸다 (Smart_Info_Station `updateDisplayFlip()` 참조).
- `push()`는 전송을 마치고 반환하므로, 반환 직후 버퍼를 다시 그려도 안전하다. `waitIdle()`은 V1 호환용 빈 함수다.
- 전송은 `push()`를 부른 태스크를 그동안 붙잡는다(풀 프레임 약 10ms). WiFi(시계 4종·Smart_Info_Station)·BLE(Stats_Monitor)와 함께 쓰는 것은 실기에서 확인됐다.
- 실측 (삭제된 원형 `Hangeul_Clock_bitbang_i2c` v1.1.2, SH1106): 4화면 풀 프레임 10.3ms / **97.3fps**. 설정값 근거는 `ds_display_config.h` 주석.
- 화면이 2픽셀 밀려 보이면 모듈 컨트롤러가 SH1106이 아니다(SSD1306/SSD1315) — `cfg.colOffset = 0`.
- **512x64 한 장 캔버스**(LovyanGFX 1bit 스프라이트 등): `display.pushCanvas((const uint8_t*)sprite.getBuffer(), reverseOrder)`.
  캔버스를 화면별로 전치(`ds::canvasToScreenPages`)해 U8g2 버퍼에 직접 쓰므로 소프트웨어 회전은 적용되지 않는다 —
  방향은 `setFlip()`, 180° 장착 시 화면 순서는 `reverseOrder`로 맞춘다 (OLED_Wide_test 참조).

### 5.2 버튼 — `ds::Buttons` (+ `ds::ButtonTiming`)

```cpp
ds::ButtonTiming t;            // debounceMs=50, longPressMs=1000, repeatDelayMs=0(끔), repeatIntervalMs=60, stableMs=0(끔)
t.repeatDelayMs = 300;         // 누르고 있으면 300ms 후 60ms 간격으로 REPEAT
buttons.begin(t);
```

- 이벤트는 **비트마스크**: `ds::BUTTON_SHORT`(놓을 때) · `BUTTON_LONG`(누른 채 1초 초과 즉시) ·
  `BUTTON_PRESS`(누르는 순간) · `BUTTON_REPEAT`. LONG과 REPEAT가 같은 update에서 함께 날 수 있다.
- 콜백 방식: `setCallbacks(idx, short, long)` 또는 `setCallback(idx, ds::BUTTON_PRESS, fn)`.
  콜백은 **`update()`를 부른 태스크**에서 실행된다.
- 조회 방식: `update()` 뒤 `if (buttons.events(0) & (ds::BUTTON_SHORT | ds::BUTTON_REPEAT)) …` (Universal_Timer 방식).
- 길게가 난 누름, 자동 반복이 시작된 누름은 놓아도 SHORT가 나지 않는다 (증가 중복 방지).
- 즉각 반응이 필요하면 `stableMs = 20` + `BUTTON_PRESS` (Game_Of_Life). 렌더링이 길어 입력을 놓칠 수 있으면
  `update()`를 5ms 주기 별도 FreeRTOS 태스크에서 부르고 콜백에서는 플래그만 세운다.
- 판정 로직은 순수 함수 `ds::ButtonFsm` — 호스트 테스트 `test/test_button_fsm.cpp`.

### 5.3 부저 — `ds::Buzzer`

- `beep(ms, hz)`, `playMelody(notes, count, loop=false)`, `stop()`, `isPlaying()`, `isLooping()`.
- `ds::Note = {주파수Hz(0=쉼표), 소리 ms, 다음 음까지 쉼 ms}`. **배열은 재생이 끝날 때까지 살아 있어야 한다** —
  `static const`로 선언한다.
- 모두 **비차단**(FreeRTOS 원샷 타이머). `delay()`로 멜로디를 만들지 않는다.
- 알람: `playMelody(ALARM, n, true)` → 끌 때 `stop()`. 알람 중 버튼 비프가 알람을 끊지 않게 하려면
  `if (!buzzer.isLooping()) buzzer.beep(...)`.
- 새 `beep()`/`playMelody()`는 진행 중인 소리를 끊는다.

### 5.4 WiFi — `ds::WifiService` (+ `ds::WifiConfig`)

```cpp
ds::WifiConfig w;
w.apName = "MyProject_Setup";   // 설정 포털 SSID
w.connectTimeoutMs = 10000;     // 저장된 AP 비차단 접속 대기 (넘으면 포털)
w.portalTimeoutS = 120;         // 0 = 무제한
w.restartOnFail = true;         // false면 실패해도 오프라인으로 계속 (DS_DECK)
w.onConnecting = [](uint32_t tick) { /* 500ms마다 진행 표시 */ };
w.onPortal = [](const char* ap) { /* 화면에 AP 이름·192.168.4.1 안내 후 display.push() */ };
bool ok = wifi.begin(w);        // 접속(+포털)이 끝날 때까지 반환하지 않는다
// loop(): wifi.loop();         // 끊기면 60초마다 재접속 시도
```

- WiFiManager 등 외부 포털 라이브러리를 쓰지 않는다. 설정 포털(열린 AP + 캡티브 DNS + SSID 목록·비밀번호 입력 페이지)은
  `ds::WifiService`에 내장돼 있다 (WiFiManager 대비 약 70KB 작다). 자격증명은 ESP32 NVS에 저장돼 다른 프로젝트와 공유된다.
- 공장 초기화: `ds::WifiService::resetSettings()`.
- 스케치에서 `WiFi.localIP()` 등을 쓰면 `#include <WiFi.h>`를 직접 넣는다.

### 5.5 NTP 시간 — `ds::TimeSync` (+ `ds::TimeSyncConfig`)

```cpp
static const char* currentTz() { return settings.timezone; }   // POSIX TZ, 예: "KST-9"
ds::TimeSyncConfig t;            // 서버 3개·SNTP 1시간·감독 6h/12h/30s/1분 기본값
t.tzProvider = currentTz;
timeSync.begin(t);
timeSync.applyTimezone();        // TZ 적용 + SNTP (재)시작 — TZ를 바꿀 때도 이 함수
// loop(): timeSync.loop();
```

- `tzProvider`는 **검증된** POSIX TZ를 돌려줘야 한다 (`ds::isValidTimezone()`).
  시간 오프셋만 저장하는 프로젝트는 `"UTC-9"`(= UTC+9, 부호 반대) 형태로 만들어 넘긴다 (Smart_Info_Station).
- `configTime(오프셋, …)`은 쓰지 않는다 — 코어가 TZ를 덮어써 UTC가 된다.
- 1초 갱신은 `millis()` 주기가 아니라 초 경계로: `ds::localTimeIsValid(time(nullptr))`,
  `ds::secondTickDue(last, now)`, `ds::clockRenderDue(...)`. 메인 루프에서 `getLocalTime()`(최대 5초 블로킹)을 쓰지 않는다.

### 5.6 설정 저장 — `ds::ConfigStore` (필드 테이블)

```cpp
struct Settings {
    uint8_t brightness = 1;
    bool    flipped = false;
    String  name = "Default";
    char    timezone[ds::kTimezoneMaxLen] = "KST-9";
};
static Settings g;
static ds::ConfigStore store;

static void onBright(const void* v) { g.brightness = *(const uint8_t*)v; display.setBrightness(g.brightness); store.setDirty(); }

// 순서 = 웹 POST 적용 순서 (먼저 적용돼야 하는 필드를 위에)
static const ds::ConfigField kFields[] = {
    DS_CFG_U8(Settings, brightness, "brightness", "bright", 1, 255, onBright),
    DS_CFG_BOOL(Settings, flipped, "is_flipped", "flip", nullptr),
    DS_CFG_STR(Settings, name, "name", "name", 64, nullptr, nullptr, 0),
    DS_CFG_CSTR(Settings, timezone, "timezone", "tz", ds::isValidTimezone, nullptr),
};
store.begin("myproj", &g, kFields, sizeof(kFields) / sizeof(kFields[0]));   // NVS 로드
```

- 타입: `U8`(min~max 검사) · `BOOL` · `STR`(Arduino String, 최대 길이) · `CSTR`(char 배열). **NVS 키는 15자 이하**.
- 로드 때 범위·검증 실패 값은 **구조체 기본값을 유지**한다. 저장(`setDirty()` → 5초 지연)은 필드가 **하나라도**
  무효면 전체를 거부한다.
- `onChange`가 `nullptr`이면 웹 변경 시 저장소가 값을 쓰고 `setDirty()`한다. 지정하면 **값 쓰기까지 그 함수가 한다**
  (하드웨어 반영 등 부수효과가 있을 때 — 버튼 경로와 같은 setter를 쓰게 한다).
- 플래그: `ds::FIELD_APPLY_ALWAYS`(값이 같아도 onChange 호출), `ds::FIELD_NO_WEB`(NVS 전용, 웹 비노출) —
  플래그를 주는 U8은 `DS_CFG_U8_F`.
- 마이그레이션: `store.begin(ns, &g, fields, n, 5000, afterLoad, beforeSave)` — `Preferences&`를 받는 훅
  (Hangeul_Clock `config_manager.cpp`의 `flip_mig` 참조). 첫 부팅(네임스페이스 없음)에도 afterLoad가 불린다.
- 지원하지 않는 타입(int 등)으로 이미 저장된 프로젝트를 옮길 때는 **기존 Preferences 코드를 유지**한다 (Stats_Monitor).

### 5.7 웹 설정 API — `ds::WebConfigApi`

```cpp
WebServer server(80);                     // 서버는 스케치가 소유한다
static ds::WebConfigApi api;
api.begin(server, store,
          [](String& json) { json += ",\"extra\":1"; },   // GET 응답 끝에 덧붙이기 (선택)
          [](const char* body) { /* 테이블 밖 키 처리, 화면 갱신 */ });
server.on("/", HTTP_GET, [] { server.send_P(200, PSTR("text/html"), PAGE_HTML); });  // 프로젝트 전용 경로
server.begin();
// loop(): server.handleClient();
```

- `GET /api/config` → 필드 테이블 JSON, `POST /api/config` → 본문의 키만 **테이블 순서대로** 파싱·검증·적용, 본문이 없으면 400.
- 큰 PROGMEM 페이지는 `send_P`로 보낸다 (`send()`는 힙에 통째로 복사해 백지 페이지가 된다).
- 테이블 밖 키는 `ds::jsonGetInt/jsonGetBool/jsonGetString(body, "key", …)`로 읽는다 (중국어 시계 `presentation`).
- 응답 JSON에 사용자 문자열을 넣을 때는 `ds::jsonEscape()`.

### 5.8 런처 진입

- 런처(esp-launcher)는 factory 파티션에, 앱은 `ota_0`에 설치된다.
- **런처 진입은 USB를 뺐다가 BTN1을 누른 채 연결하거나 리셋하고, BTN1을 2초 더 누르고 있기뿐이다** (모든 프로젝트 공통 규칙). 부트로더가 처리하므로 앱 코드와 상관없다.
- 앱 안에서 런처로 가는 기능(버튼 길게 누르기·메뉴 등)을 넣지 않는다. 그래서 DeskStreamV2Core 0.11.0에서 `ds::returnToLauncher()`를 지웠다 (V1 DeskStreamCore 0.9.0과 같음).

### 5.8.1 화면 자동 꺼짐 — `ds::ScreenSleep` (0.11.0~)

- 활동마다 `if (sleep.touch(now)) { display.setPower(true); /* 이 입력은 버린다 */ }`, `loop()`마다 `if (sleep.tick(now, keepOn)) display.setPower(false);`.
  기본 5분, 꺼진 화면을 깨우는 첫 누름은 깨우기만 한다. 예: Tilt_Level·Tilt_Fluid·Morse_Trainer·Universal_Timer.

### 5.8.2 MPU-6050 — `ds::Mpu6050` (0.11.0~)

- `mpu.begin(kMpuSdaPin, kMpuSclPin, 0x68, 400000, &who)`가 센서 전용 HW I2C 버스(I2C_NUM_0)를 만들고 장치를 한 번 붙여 둔다
  (V2 배선 SDA GPIO 8 / SCL GPIO 20). 범위·필터는 `writeReg()`, 읽기 `readAccel()`·`readAccelGyro()`, 자이로 맞추기 `calibrateGyro()`,
  DMP `dmpBegin()`·`dmpRead()`. V2 화면은 BitBang이라 `display.waitIdle()`이 필요 없다.

### 5.9 기타

- `ds::Logger`: `attachDisplay(&display, 0, u8g2_font_6x10_tf)` 후 `addLog()`/`updateLastLog()` — 시리얼 + 화면 0에 4줄 부팅 로그.
- `ds::utf8CharLen(p, remaining)`: UTF-8 글자 길이 (0을 돌려주지 않음 — `i += len` 루프 안전).
- `ds::isValidTimezone(tz)`: `setenv("TZ")`에 넣기 전 화이트리스트 검증.

---

## 6. 새 프로젝트 체크리스트

1. 폴더 `<ProjectName>/<ProjectName>.ino`, 파일 첫 줄 `// worynim@gmail.com` + Doxygen `@file/@brief/@details` 헤더.
2. `#include <DeskStreamV2Core.h>` — 화면·버튼·부저·WiFi·NTP·설정은 §5 모듈로.
3. 프로젝트 전용 상수는 `config.h`에, 보드 공통 값은 `ds_board.h`에서 (복제 금지).
4. 조작은 §3.1에 맞춘다 — 누르는 화면에 중요한 정보 두지 않기. 런처 복귀 버튼은 넣지 않는다 (§5.8).
5. 앱 크기가 1.25MB에 가까우면 공통 `partitions.csv` + `Huge APP` (§2). 어떤 경우에도 1.5MB 이하.
6. Arduino 의존 없는 순수 로직은 별도 `.h/.cpp`로 분리해 `test/`에 호스트(g++) 테스트를 둔다.
7. 문서는 두 벌로 쓴다 — 영문 `README.md`와 한국어 `README.ko.md`(짧게: 기능·조작·설치). 맨 위에 서로 가는 링크
   (영문 `**English** | [한국어](README.ko.md)`, 한국어 `[English](README.md) | **한국어**`). 자세한 설명(하드웨어·파일 구성·빌드·테스트)은
   `GUIDE.md`/`GUIDE.ko.md`에 둔다. 웹 플래셔 카드의 README 링크가 화면 언어에 따라 `README.ko.md`/`README.md`를 연다.
   프로젝트 `RELEASE_NOTES.md`도 작성.
8. 루트 `README.md`·`README.ko.md` 프로젝트 목록, 루트 `RELEASE_NOTES.md`, 라이브러리 README(두 벌)의 "사용 중인 스케치"에 추가.
9. 웹 플래셔·런처에 올리려면 `firmware/projects.json`에 항목을 넣는다. `order`가 웹 플래셔·런처 목록 번호다 —
   **V1 저장소와 같은 번호를 쓴다** (V2에 없는 프로젝트 번호는 비워 둔다). export 빌드 후 `node tools/collect-firmware.mjs` (README "웹 플래셔").
   - **주의**: 전체 실행은 로컬에 `build/` Export가 없는 프로젝트를 SKIP하고 그 `firmware/<id>/`를 지우며 manifest에서도 뺀다.
     모든 프로젝트의 Export가 있는 PC에서만 전체 실행하고, 실행 뒤 `git status`로 다른 프로젝트 배포본이 지워지지 않았는지 확인한다.

### V1 프로젝트를 옮길 때

1. V1 저장소의 프로젝트 폴더를 복사한다 (`build/`·`리뷰.md`·`PLAN.md` 제외).
2. `#include <DeskStreamCore.h>` → `<DeskStreamV2Core.h>`. 주석의 핀 번호·전송 방식 설명을 V2에 맞춘다.
3. 핀·ADC·UART를 직접 쓰는 곳, `sendF()`로 패널 명령을 보내는 곳을 찾아 §1의 9·10번 규칙에 맞게 고친다.
4. 임시 폴더로 컴파일 → 실기 확인 → 프로젝트 README·RELEASE_NOTES, 루트 README·RELEASE_NOTES 갱신.
5. [`V1_SYNC.md`](./V1_SYNC.md) 대응표에 V1 기준·V2 버전을 추가한다.

이미 옮긴 프로젝트에 V1의 새 변경을 반영할 때는 `scripts/v1-sync.sh`와 `/sync-v1` 스킬
(`.claude/skills/sync-v1/SKILL.md`)을 쓴다.

---

## 7. 라이브러리를 고쳐야 할 때

- 새 기능이 둘 이상의 프로젝트에 쓰일 만하면 **라이브러리에 넣는다.** 한 프로젝트 전용이면 스케치에 둔다.
- 설정값은 매크로가 아니라 **설정 구조체 필드**로 받는다 (라이브러리는 스케치의 `config.h`를 볼 수 없다).
  기존 동작이 바뀌지 않도록 새 옵션의 기본값은 "끔"으로 둔다.
- 순수 로직이면 `src/`에 Arduino 의존 없이 두고 `test/`에 테스트를 추가한 뒤 `test/run_all.sh` 표에 등록한다.
- `library.properties`의 `version`과 `DeskStreamV2Core.h`의 `DS_CORE_VERSION`을 함께 올리고,
  `libraries/DeskStreamV2Core/RELEASE_NOTES.md`에 기록한다 (호환이 깨지면 명시).
- **이 라이브러리를 쓰는 모든 스케치를 다시 빌드한다** (목록은 라이브러리 README "사용 중인 스케치").
  특히 앱 크기를 확인한다.

```bash
bash libraries/DeskStreamV2Core/test/run_all.sh     # 라이브러리 호스트 테스트
```
