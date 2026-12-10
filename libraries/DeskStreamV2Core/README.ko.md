[English](README.md) | **한국어**

# DeskStreamV2Core

DeskStream **V2** 보드(ESP32-C3 + 1.3" SH1106 128x64 × 4) 서브 프로젝트들이 함께 쓰는 공통 모듈 Arduino 라이브러리입니다.
DeskStream(V1) 저장소의 DeskStreamCore v0.6.1을 가져와 **보드 정의와 화면 전송 계층만** V2 하드웨어에 맞게 바꿨습니다.
화면 전송은 `Hangeul_Clock_bitbang_i2c` v1.1.2의 4버스 동시 BitBang(SCL 공유 + 화면별 SDA, 캡처 후 재생)입니다
(같은 회로의 DeskStreamV3Core v0.7.0에서 라이브러리로 정리한 것을 가져와 화면만 128x64로 맞췄습니다).
API(`ds::DisplayCore` 등)는 V1과 같습니다.

https://www.youtube.com/playlist?list=PL2He47zwR3XjQv_0kjdzW76SOO_vlLyVU

## 설치 (PC마다 1회)

```bash
bash scripts/link-arduino-lib.sh
```

저장소의 `libraries/DeskStreamV2Core`를 Arduino 스케치북의 `libraries/` 폴더(기본 `~/Documents/Arduino/libraries`)에
심볼릭 링크로 연결합니다. Arduino IDE / arduino-cli 모두 이 링크를 통해 라이브러리를 찾습니다.

> V1 `DeskStreamCore`·V3 `DeskStreamV3Core`와 **이름이 달라** 스케치북에 링크를 함께 둘 수 있습니다.
> V2 스케치는 `<DeskStreamV2Core.h>`를 include 합니다.

## 사용

스케치(.ino)에서 반드시 묶음 헤더를 include 합니다. Arduino IDE는 `src/` 루트의 헤더 이름으로
라이브러리를 찾으므로 하위 폴더 헤더만 include 하면 라이브러리가 빌드에 포함되지 않습니다.

```cpp
#include <DeskStreamV2Core.h>

ds::DisplayCore disp;
ds::Buttons buttons;

void setup() {
    disp.begin();                         // 기본값 = 반주기 150ns · U8G2_R2 · 열 보정은 저장된 OLED 종류(SH1106 = 2, SSD1306 = 0)
    buttons.begin();
    buttons.setCallbacks(0, onShort, onLong);
}
void loop() {
    buttons.update();
    disp.screen(0).drawStr(0, 10, "Hello");
    disp.push();                          // 바뀐 페이지만, 4버스 동시 전송
}
```

모든 심볼은 `namespace ds` 안에 있습니다. 프로젝트별 값은 `ds::DisplayConfig`·`ds::WifiConfig`·
`ds::TimeSyncConfig`·`ds::ButtonTiming` 구조체로 넘깁니다 (화면 기본값 = Hangeul_Clock_bitbang_i2c 채택값, 그 외 = V1 Hangeul_Clock 채택값).
쓰지 않는 모듈의 코드는 링커가 제거합니다.

> 필요한 라이브러리: `U8g2` (Arduino 라이브러리 매니저). WiFi 설정 포털은 이 라이브러리에 내장돼 있어
> WiFiManager는 필요 없습니다 (v0.6.0~).

## 모듈

| 파일 | 내용 | 출처 |
|:--|:--|:--|
| `src/ds_board.h` | V2 핀 맵(버튼·부저·마이크·SCL·버스별 SDA·화면↔버스)·OLED 주소·화면 치수 | 루트 `HARDWARE.md` |
| `src/display/ds_display.*` | **DisplayCore** — U8G2 SH1106 4개(개별 1KB 버퍼)·셰도 diff·4버스 동시 전송(실패 시 순차 폴백)·밝기(기본 10)/반전/플립·패널 전원(`setPower`)·FPS 벤치마크 | V2 display_manager + V1 |
| `src/display/ds_panel_type.*` | OLED 종류(SH1106 / SSD1306) — NVS `ds_board`/`oled` 저장, BTN2+RESET 2초 전환 판정. `DisplayCore::begin()`이 처리 | 신규 |
| `src/display/ds_screen_sleep.h` | `ds::ScreenSleep` — 활동이 없으면 N분(기본 5분) 뒤 화면 끄기, 꺼진 뒤 첫 입력은 깨우기만 (`DisplayCore::setPower()`와 함께) | V1 DeskStreamCore 0.9.0 |
| `src/display/ds_display_config.h` | 화면 엔진 설정(회전·열 보정·반주기·SCL 대기·자가 복구 한도) + 실측 근거 | V2 config.h |
| `src/display/ds_i2c_platform.*` | 셰도 버퍼·캡처 후 재생·부팅 버스 스캔·버스 자가 복구 | V2 i2c_platform |
| `src/display/ds_bitbang_i2c.*` | 4버스 동시 BitBang 드라이버 (레지스터 직접·보정 NOP·니블 표) | V2 bitbang_i2c |
| `src/display/ds_bitbang_core.h` | 비트 마스크·ACK 극성·열 구간 합집합 (순수) | V2 bitbang_i2c_core.h |
| `src/display/ds_frame_diff.h` | 페이지 타일 diff (순수, 워드 비교) | V2 frame_diff.h |
| `src/display/ds_canvas.*` | 512x64 1bpp 캔버스 → 화면별 페이지 버퍼 전치 (순수) — `DisplayCore::pushCanvas()` | V1 ds_canvas |
| `src/input/ds_buttons.*` | 4버튼 폴링 — 콜백(짧게/길게/누름/반복) 또는 이벤트 조회 | Hangeul_Clock + Universal_Timer |
| `src/input/ds_button_fsm.h` | 버튼 판정 상태 머신 — 자동 반복·안정 디바운스 옵션 (순수) | Hangeul·Universal_Timer·Game_Of_Life |
| `src/sound/ds_buzzer.*` | 비차단 비프·멜로디·반복 알람 (FreeRTOS 타이머, 어느 태스크에서나 호출 가능) | Hangeul_Clock (Universal_Timer v1.2.0~는 duty 감쇠용 자체 `BellBuzzer`) |
| `src/net/ds_wifi.*` | 저장 AP 비차단 접속(재시도 후 오프라인) → 저장된 AP가 없으면 **자체 설정 포털**(열린 AP·캡티브 DNS·SSID 목록) → 끊김 재접속 | Hangeul_Clock v2.10.0 + 자체 포털 |
| `src/net/ds_wifi_portal_util.*` | 부팅 접속 단계 결정·포털 입력 검증(SSID·비밀번호 길이)·HTML 이스케이프 (순수) | 신규 |
| `src/net/ds_time_sync.*` | NTP 재동기화 감독·드리프트 기록 (`sntp_sync_time` 대체) | Hangeul_Clock v2.10.0 |
| `src/net/ds_time_sync_policy.h` | NTP 재동기화 시점·1초 렌더 트리거 규칙 (순수) | Hangeul_Clock v2.10.0 |
| `src/net/ds_tz_util.*` | POSIX TZ 문자열 화이트리스트 검증 (순수) | Hangeul_Clock v2.10.0 |
| `src/net/ds_web_config.*` | 필드 테이블 기반 `GET/POST /api/config` + `jsonEscape` | Hangeul·Chinese_Clock web_manager |
| `src/store/ds_config.*` | 필드 테이블 기반 NVS 로드·검증·지연 저장·마이그레이션 훅 | Hangeul_Clock config_manager |
| `src/sensor/ds_mpu6050.*` | `ds::Mpu6050` — MPU-6050 공용 드라이버 (센서 전용 HW I2C 버스를 만들고 장치를 한 번 붙여 두고 씀), 자이로 맞추기, DMP | V1 DeskStreamCore 0.9.0 (V2 버스) |
| `src/sys/ds_ble_bonds.*`, `ds_ble_bond_policy.h` | `ds::selectBleBondStore()` — 앱별 NimBLE 본딩 저장소(다른 앱 것은 NVS 백업), `ds::bleStaticRandomAddr()` 앱별 고정 랜덤 주소 | V1 DeskStreamCore 0.8.0 |
| `src/util/ds_json_lite.*` | 평평한 JSON 키 값 파서 (순수) | 신규 (parseVal 대체) |
| `src/util/ds_logger.*` | 부팅 로그 (시리얼 + OLED 한 화면 4줄) | Hangeul_Clock v2.10.0 |
| `src/util/ds_utf8.h` | UTF-8 리딩 바이트 길이 판정 (순수) | Hangeul_Clock v2.10.0 |

사용 중인 스케치: OLED_Wide_test (v1.4.0~), Game_Of_Life (v1.2.0~), Universal_Timer (v1.3.0~), Hangeul_Clock (v2.12.0~), ENG_Clock (v1.2.0~), Chinese_Clock (v1.2.0~), World_Clock (v0.2.0~), Smart_Info_Station (v2.11.0~), Stats_Monitor (v1.7.0~), Screen_To_OLEDs (펌웨어 v2.4.0~), Agent_Monitor (펌웨어 v0.8.0~), DS_DECK (v1.7.0~), Sound_Visualizer_4_OLEDs (v3.7.0~, v0.8.0 마이크 상수 사용), Wireless_Analyzer (v0.6.0~), Page_Turner (v1.2.0~), Tune_Tempo (v0.2.0~, 마이크 상수 사용), Desk_Runner (v0.6.0~, 부저는 자체 신디사이저), Tilt_Fluid (v0.2.0~), Tilt_Level (v0.2.0~), Morse_Trainer (v0.3.0~), Air_Mouse (v0.2.0~).

## 테스트

Arduino 의존이 없는 순수 모듈은 호스트(g++)에서 검증합니다.

```bash
bash libraries/DeskStreamV2Core/test/run_all.sh
```

| 파일 | 내용 |
|:--|:--|
| `test/test_tz_util.cpp` | POSIX TZ 화이트리스트 검증 |
| `test/test_utf8_len.cpp` | UTF-8 리딩 바이트 판정 (4바이트 오판정 회귀, 한글·한자 포함) |
| `test/test_time_sync_policy.cpp` | NTP 재동기화 정책·1초 렌더 트리거·millis 랩 구간 |
| `test/test_json_lite.cpp` | JSON 키 값 파서 (키 오프셋 버그 회귀, 문자열 속 키 오인, 이스케이프·잘림 거부) |
| `test/test_ble_bond.cpp` | 본딩 저장소 바꾸기 결정(주인 표시·중간에 끊김·이전 보드), 고정 랜덤 주소 규칙 |
| `test/test_screen_sleep.cpp` | 화면 자동 꺼짐 시간 세기, 꺼진 뒤 첫 입력은 깨우기만, 끄지 않는 동안(keepOn)·millis 넘침 |
| `test/test_wifi_portal.cpp` | 부팅 접속 단계(저장된 AP가 있으면 포털 대신 오프라인), 포털 SSID·비밀번호 검증, SSID HTML 이스케이프(스크립트 삽입 방지) |
| `test/test_canvas.cpp` | 512x64 캔버스 전치 좌표·화면 경계·무작위 패턴 전 픽셀 왕복 |
| `test/test_bitbang_core.cpp` | BitBang 비트 순서(MSB 먼저)·니블 표·ACK 극성·열 구간 합집합 (V2) |
| `test/test_frame_diff.cpp` | 페이지 타일 diff 구간·셰도 갱신이 바이트 루프와 같은지 (V2) |
| `test/test_button_fsm.cpp` | 버튼 짧게/길게 경계·바운스·millis 랩·자동 반복·LONG\|REPEAT 동시·안정 디바운스 |

## 규칙

- 라이브러리는 스케치의 `config.h`를 볼 수 없으므로, 프로젝트별 값은 매크로가 아닌 설정 구조체로 넘깁니다.
- 라이브러리를 고치면 이미 전환한 스케치를 모두 다시 빌드합니다.
- 버전은 `library.properties`의 `version`과 `DeskStreamV2Core.h`의 `DS_CORE_VERSION`을 함께 올립니다. 변경 내역은 [RELEASE_NOTES.md](./RELEASE_NOTES.md)에 기록합니다.
