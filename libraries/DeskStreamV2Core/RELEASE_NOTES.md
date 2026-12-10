# DeskStreamV2Core Release Notes

> v0.6.1 이하는 DeskStream(V1) 저장소 `DeskStreamCore`의 이력이다.

## [v0.11.0] - 2026-12-11
### V1 DeskStreamCore 0.8.0·0.9.0 반영
- **기본 밝기 10**: `DisplayConfig::brightness`(기본 10)를 `begin()` 끝에서 건다. 밝기를 정하지 않던 앱이 U8g2 초기값(0xCF, 매우 밝음)으로 켜지지 않는다.
- **`ds::Buzzer` 스레드 안전**: 다른 태스크(모스 키 태스크 사이드톤, Tune_Tempo 메트로놈)에서 불러도 뮤텍스로 보호하고, 오래된 타이머 만료가 새 소리를 끊지 않는다.
- **`ds::WifiService`**: 저장된 WiFi가 있으면 접속에 실패해도 포털을 열지 않고 10초씩 3번 시도한 뒤 오프라인으로 시작해 1분마다 재접속한다. 포털은 저장된 WiFi가 없을 때만.
- **`ds::selectBleBondStore()`·`ds::bleStaticRandomAddr()`**: 앱별 NimBLE 본딩 저장소와 고정 랜덤 주소 (Page_Turner·Air_Mouse).
- **화면 자동 꺼짐** `ds::ScreenSleep` + `DisplayCore::setPower()`.
- **MPU-6050 공용 드라이버** `ds::Mpu6050`: Tilt_Level·Air_Mouse·Tilt_Fluid의 드라이버를 합쳤다. V2는 화면이 BitBang이라 `begin(sda, scl, …)`이
  센서 전용 HW I2C 버스(I2C_NUM_0)를 만들고 장치를 **한 번** 붙여 둔다 (예전엔 읽을 때마다 붙였다 뗐다). 전송 실패 때 버스를 리셋하는 것은 예전과 같다.
- `ds::returnToLauncher()` 삭제 — 쓰는 앱이 없었고 런처 진입은 BTN1을 누른 채 리셋할 때만이다.
- 호스트 테스트 `test_ble_bond`·`test_screen_sleep` 추가.

## [v0.10.1] - 2026-12-04
### 🐛 RESET 뒤 정적인 화면(OLED4 버튼 화면)이 빈 채로 남는 문제
- 증상: Morse_Trainer·Desk_Runner를 RESET 버튼으로 다시 켜면 OLED4(KEY/JUMP 버튼 화면)가 비어 있다. 런처에서 실행하면 정상.
- 원인(유력): `DisplayCore::push()`의 diff가 셰도 버퍼를 **보내기 전에** 갱신하고, 전송이 실패해도 되돌리지 않았다.
  RESET은 OLED 모듈을 리셋하지 않아 전송 도중에 리셋되면 패널이 어긋난 상태로 남고, 그때 첫 전송이 실패하면
  내용이 바뀌지 않는 화면은 다시 보내지 않았다.
- 고침: 순차 폴백까지 실패한 페이지는 셰도를 무효화해 다음 `push()`에서 다시 보낸다.
  `begin()` 첫머리에서 버스 복구(SCL 펄스 + STOP)를 하고, 초기화 시퀀스를 4화면 모두 한 번 더 보낸다
  (실기: 첫 수정 뒤 RESET에서 OLED4가 상하좌우 뒤집혀 나온 적이 있다 = 방향 명령 누락). 응답 없는 화면은 그 전에 버스를 복구한다.
- `setFlip()`: 방향 명령을 같은 값으로 두 번 보낸다 (부팅 때 setFlip을 부르는 Game_Of_Life·Stats_Monitor·Wireless_Analyzer·시계 3종).
  Smart_Info_Station(seg/com 직접 전송)과 Page_Turner(화면 끄기·켜기)는 앱 코드에서 두 번 보내도록 고쳤다.
- `begin()`: 패널 RAM 132열 전체를 열 0부터 한 번 지운다. 0.96" SSD1306 패널을 기본 1.3" 설정으로 켤 때 화면 오른쪽 끝 2픽셀 세로 노이즈가 남던 것.
- API 변경 없음. 이 라이브러리를 쓰는 스케치를 다시 빌드하면 적용된다.
- 실기 확인: Morse_Trainer에서 4화면 응답, 0.96" 노이즈 사라짐. 다른 앱은 빌드만 확인했다.

## [v0.10.0] - 2026-11-24
### 🖥️ SSD1306 OLED 지원 — BTN2+RESET으로 종류 전환
- `display/ds_panel_type.*`: OLED 종류(SH1106 / SSD1306)를 NVS 이름공간 `ds_board`, 키 `oled`(u8: 0 = SH1106, 1 = SSD1306)에 둔다.
  값이 없으면 SH1106 — 지금까지와 같다. 런처(esp-launcher `deskstream_v2_c3`)도 같은 키를 읽는다.
- `DisplayCore::begin()`: 저장된 종류로 열 보정(SH1106 = 2, SSD1306 = 0)을 정한다. 전원·RESET으로 켜졌고 **BTN2를 2초 누르고 있으면**
  종류를 바꿔 저장하고 4화면에 "OLED: SSD1306 / Saved."를 보여 준 뒤 BTN2를 뗄 때까지 기다린다.
  딥슬립 깨우기(Page_Turner가 BTN2로 깨움)·소프트웨어 재시작은 무시한다.
- `DisplayConfig::colOffset`: 기본값 -1의 뜻이 "U8g2 기본값(2)"에서 "저장된 종류"로 바뀌었다. 0 이상을 주면 그 값을 쓴다 (설정하는 앱은 없음).
- 호스트 테스트 `test_panel_type` 추가. **이 라이브러리를 쓰는 모든 스케치를 다시 빌드해야 전환이 동작한다.**

## [v0.9.0] - 2026-11-24
### 🚀 `ds::returnToLauncher()` — 런처로 돌아가기 (V1 v0.7.0 반영)
- `sys/ds_launcher.*`: factory 파티션(런처 esp-launcher)이 있으면 다음 부팅을 런처로 정하고 재시작한다.
  런처가 없거나 부팅 파티션을 바꾸지 못하면 아무것도 바꾸지 않고 `false` 를 돌려준다. V1 파일을 그대로 가져왔다.
- 라이브러리에만 추가했다 — 아직 이 함수를 부르는 스케치는 없다 (런처 진입은 BTN1(GPIO 3)을 누른 채 리셋, 2초 유지).

## [v0.8.0] - 2026-11-17
### 🎤 마이크 핀 상수 추가
- `ds_board.h`: `ds::kMicPin = 4`, `ds::kMicAdcChannel = 4`(ADC1_CH4). C3의 ADC2는 continuous(DMA) 모드를 지원하지 않아 마이크를 ADC1 핀에 둔다.
- 기존 API 변경 없음 — 상수만 추가했다. 사용처: Sound_Visualizer_4_OLEDs v3.7.0 (실기 확인 — 마이크 입력 정상).

## [v0.7.0] - 2026-11-17
### 🖥️ DeskStream V2 보드로 이식 (SH1106 128x64 × 4, 4버스 동시 BitBang)
- 라이브러리 이름은 `DeskStreamV2Core`(묶음 헤더 `DeskStreamV2Core.h`) — V1 `DeskStreamCore`·V3 `DeskStreamV3Core`와 스케치북에 함께 둘 수 있다.
- DeskStream(V1) v0.6.1에서 **보드 정의와 화면 전송 계층만** 바꿨다. 버튼·부저·WiFi·NTP·설정·웹 모듈과 API는 그대로다.
  같은 회로를 쓰는 DeskStreamV3Core v0.7.0(V1 v0.6.1 + `Hangeul_Clock_bitbang_i2c` v1.1.2 전송 계층)을 가져와 화면만 V2에 맞췄다.
- `ds_board.h`: 버튼 3/5/21/9, 부저 6, SCL 0(공유), 버스별 SDA 2/1/10/7, 화면↔버스 `{0,1,2,3}`(화면 0~3 = 왼쪽부터 OLED1~4), 주소 0x3C,
  화면 128x64(8페이지, 버퍼 1KB).
- 화면 전송: V1의 HW I2C 태스크 + 고속 SW I2C 대신 **4버스 동시 BitBang**(`ds_bitbang_i2c`·`ds_bitbang_core`·`ds_frame_diff`·
  캡처 후 재생 `ds_i2c_platform`). 동시 재생에 실패한 화면은 순차 경로로 다시 보낸다. 부팅 시 4버스 0x3C 응답을 시리얼에 보고한다.
- `DisplayCore`: U8G2 SH1106 128x64 × 4. `DisplayConfig`는 `rotation`·`colOffset`(기본 -1 = U8g2 기본값, SH1106은 2)·`halfBitNs`(150)·
  `sclSpinMax`·`stretchTimeoutUs`·`errorThreshold`. `waitIdle()`은 전송이 동기라 빈 함수(V1 API 호환).
- V1에서 없어진 것: `ds::kHwSdaPin`·`kHwSclPin`·`kSwSdaPin`·`kSwSclPin`, `kOledAddr` 배열(값 하나로 바뀜),
  `DisplayConfig`의 `hwI2cHz`·`hwMergedPageTx`·`sw*`·`*TimeoutMs`·`hwTask*`.
- `ds_canvas`: 512x64 캔버스 → 1024바이트 페이지 버퍼 (V1과 같음).
- 호스트 테스트 9종 통과 (`test_canvas` 512x64, `test_bitbang_core`·`test_frame_diff` 포함).
- 실기 확인(2026-11-17, OLED_Wide_test v1.4.0): 부팅 스캔 4버스 0x3C OK, 30fps(스케치 상한), 동시 재생 실패 로그 없음. 반주기 목표 150ns / 실측 293ns.
  - 방향은 V1과 같다: `U8G2_R2` + `setFlip(false)`가 정방향, 버퍼 직접 쓰기(`pushCanvas`)는 `setFlip(true)`가 정방향.
  - V3Core에서 가져온 화면↔버스 `{3,2,1,0}`은 V2 PCB에서 화면 순서가 4-3-2-1로 뒤집혀 `{0,1,2,3}`으로 고쳤다.
  - FPS 벤치마크(`runFpsBenchmark`)는 아직 돌리지 않았다.

## [v0.6.1] - 2026-11-10
### 🐛 `ds::utf8CharLen` — 남은 길이가 256 의 배수면 0 반환 (무한 루프)
- 남은 바이트 수 `remaining` 을 `(uint8_t)` 로 잘라 비교해서 **256·512·768… 이 남으면 0 을 반환**했다.
  함수 문서는 0 이 되지 않음을 보장했고 호출부가 `i += len` 으로 전진하므로, 그 지점에서 루프가 영원히 돌았다
  (Agent_Monitor 에서 340바이트 메시지의 256바이트 남은 지점에서 장치가 멈춤). `int` 로 비교하도록 고쳤다.
- 회귀 테스트 6건 추가 (`test_utf8_len` 35건 — 옛 코드에서는 5건 실패). 8종 전부 통과.

## [v0.6.0] - 2026-11-10
### 📶 WiFiManager 제거 — 자체 설정 포털
- `ds::WifiService` 포털을 WiFiManager 대신 직접 구현했다: 열린 AP(`apName`) + 캡티브 DNS(모든 도메인 → 192.168.4.1)
  + 설정 페이지(주변 SSID 목록 — 신호 세기 순·중복 제거, 직접 입력, 비밀번호) → 그 자리에서 연결 시도 →
  실패하면 이유(네트워크 없음 / 비밀번호·거부 / 시간 초과)를 페이지에 표시.
  - API(`WifiConfig`·`begin`·`loop`·`resetSettings`)는 그대로 — 스케치 변경 없음.
  - 자격증명은 `WiFi.begin(ssid, pass)`로 ESP32 NVS에 저장 — WiFiManager와 같은 곳이라 **기존 기기 설정 유지**.
  - `resetSettings()`는 `WiFi.disconnect(true, true)`로 저장된 AP를 지운다.
- **크기**: 웹서버를 쓰는 스케치 기준 WiFiManager 약 90KB → 자체 포털 약 18KB (**약 74KB 감소**).
  `library.properties`의 `depends`에서 WiFiManager를 뺐다 — 설치하지 않아도 빌드된다.
- 보안: 페이지에 찍히는 SSID(누구나 정할 수 있는 값)는 HTML 이스케이프한다. 설정 AP는 예전과 같이 **암호 없는 열린 AP**다.
- 순수 함수 `ds_wifi_portal_util`(SSID·비밀번호 검증, HTML 이스케이프) + 호스트 테스트 `test_wifi_portal` 20건 — 8종 통과.

## [v0.5.0] - 2026-11-09
### 🧩 512x64 캔버스 지원 (3단계)
- `display/ds_canvas.*`: `ds::canvasToScreenPages(canvas, width, column, out)` — 행 우선·MSB 먼저 1bpp 캔버스
  (LovyanGFX 1bit 스프라이트·Game_Of_Life 엔진 버퍼)를 화면별 SSD1306 페이지 버퍼로 전치하는 순수 함수.
- `DisplayCore::pushCanvas(canvas, reverseOrder)`: 4화면 전치 + `push()` (180° 장착 시 화면 순서 뒤집기 옵션).
- 호스트 테스트 `test_canvas`(7건, 무작위 패턴 전 픽셀 왕복 포함) — 7종 통과.
- 사용 중인 스케치: 12개 전부 (Sound_Visualizer_4_OLEDs v3.5.0, Screen_To_OLEDs v2.3.0, OLED_Wide_test v1.3.0 추가).

## [v0.4.0] - 2026-11-09
### 🧩 U8g2 프로젝트 6종 전환에 필요한 확장 (2단계)
- **버튼** (`ds_button_fsm.h` · `ds_buttons.*`):
  - 이벤트를 **비트마스크**로 돌려준다 (`BUTTON_SHORT | BUTTON_LONG | BUTTON_PRESS | BUTTON_REPEAT`).
    한 번의 update에서 LONG과 REPEAT가 함께 날 수 있다 — Universal_Timer에서 REPEAT가 LONG을 덮어쓰던 문제가 사라졌다.
  - `ButtonTiming`에 자동 반복(`repeatDelayMs`·`repeatIntervalMs`)과 안정 디바운스(`stableMs`) 추가. 둘 다 기본 0(끔) — 시계 동작은 그대로.
  - `BUTTON_PRESS`(누르는 순간) 이벤트, `setCallback(idx, ev, fn)`, 조회 API `events(idx)`·`isPressed(idx)`.
  - (호환 깨짐: `ButtonFsm::update()` 반환형 `ButtonEvent` → `uint8_t` 비트마스크)
- **부저**: `playMelody(notes, count, loop)` — `loop=true`면 `stop()`까지 반복(알람). `stop()`·`isLooping()` 공개.
- 호스트 테스트: `test_button_fsm` 30건(자동 반복·LONG|REPEAT 동시·안정 디바운스 추가).
- 사용 중인 스케치: 시계 3종 + Game_Of_Life v1.1.0, Universal_Timer v1.1.0, Stats_Monitor v1.6.0, GPS_DASH v2.7.0,
  DS_DECK v1.6.0, Smart_Info_Station v2.10.0.

## [v0.3.0] - 2026-11-09
### 🧩 ENG_Clock · Chinese_Clock 전환에 필요한 확장 (1단계 ②)
- `ConfigField` 플래그 `FIELD_NO_WEB`: NVS에만 저장하고 웹 API(GET/POST)에서 건너뛴다 — 웹이 여러 필드를
  묶은 계산 키로 다루는 경우(중국어 시계 `presentation` = display_mode + script_type).
- `DS_CFG_U8_F` 매크로 (플래그 지정 U8 필드).
- `WebConfigApi::AfterPost` 훅이 POST 본문(`const char*`)을 받는다 — 테이블 밖 키를 `jsonGetInt` 등으로 처리.
  (호환 깨짐: 훅 시그니처 `void()` → `void(const char*)`. Hangeul_Clock 반영)
- 사용 중인 스케치: Hangeul_Clock v2.11.0, ENG_Clock v1.1.0, Chinese_Clock v1.1.0.

## [v0.2.0] - 2026-11-09
### 🧩 서비스 모듈 추가 (1단계: Hangeul_Clock v2.10.0에서 추출)
- **화면 엔진** `ds::DisplayCore` (+ `ds::I2CPlatform`, 고속 SW I2C): U8G2 4개 개별 버퍼, 셰도 diff,
  HW 태스크/SW 병렬 전송, 재시도 마스크·버스 복구, 밝기/반전/플립, FPS 벤치마크.
  `config.h` 매크로 → `ds::DisplayConfig` 런타임 설정(기본값 = 1.1MHz·병합 전송·SW 100ns).
  - 셰도 비교를 함수 호출 대신 포인터로 직접 한다 (같은 결과, 루프 오버헤드만 줄임).
  - SW gpio 콜백이 하드코딩 핀 대신 `u8x8->pins`를 쓴다.
  - 수정: HW 명령 패킷 콜백의 넘침 플래그가 매 호출 초기화되던 문제 (넘친 패킷이 잘린 채 전송될 수 있었다).
- **입력** `ds::Buttons` + 순수 상태 머신 `ds::ButtonFsm` (짧게 > 50ms, 길게 > 1000ms — 기존과 동일).
- **부저** `ds::Buzzer`: 비프와 멜로디를 FreeRTOS 타이머로 **비차단** 재생.
- **네트워크** `ds::WifiService`(비차단 접속·포털·재접속), `ds::TimeSync`(NTP 감독, `tzProvider` 콜백).
- **설정** `ds::ConfigStore`(필드 테이블·NVS·지연 저장·마이그레이션 훅) + `ds::WebConfigApi`(GET/POST `/api/config`).
  - 로드 때 모든 필드를 검증한다 (범위 밖·잘못된 문자열은 기본값 유지). 저장은 하나라도 무효면 전체 거부.
  - 마이그레이션 훅은 NVS 네임스페이스가 없는 첫 부팅에도 불린다.
- **유틸** `ds::Logger`(시리얼 + OLED 4줄), 순수 JSON 파서 `ds_json_lite`.
- `library.properties`: `depends=U8g2, WiFiManager`.
- 호스트 테스트 6종(151건) — `test_json_lite`, `test_button_fsm` 신설.

## [v0.1.0] - 2026-11-09
### 🏗️ 라이브러리 기반 신설 (0단계)
- Arduino 라이브러리 골격 추가: `library.properties`, 묶음 헤더 `DeskStreamCore.h`(`DS_CORE_VERSION`), `namespace ds`.
- `ds_board.h`: 공통 핀 맵(BTN 1·4·10·9, 부저 7, HW I2C 5/6, SW I2C 2/3), OLED 주소(0x3C/0x3D), 화면 치수.
- Hangeul_Clock v2.10.0 에서 순수 모듈을 옮김(로직 변경 없음, 네임스페이스만 적용):
  - `display/ds_i2c_retry_policy.h`, `net/ds_time_sync_policy.h`, `net/ds_tz_util.*`, `util/ds_utf8.h`
  - `TIMEZONE_MAX_LEN` 매크로 → `ds::kTimezoneMaxLen` 상수 (값 48 동일)
- 호스트 테스트 4종과 `test/run_all.sh` 이전 — 109건 통과.
- 이 버전을 include 하는 스케치는 없었습니다 (v0.2.0에서 Hangeul_Clock 전환).
