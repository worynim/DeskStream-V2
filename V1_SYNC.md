# V1 → V2 동기화 기준

DeskStream(V1, `../DeskStream`)의 변경을 V2에 맞춰 반영할 때 쓰는 기준 문서다.
`scripts/v1-sync.sh`가 아래 `sync` 블록을 읽어 반영할 변경을 찾는다. 절차는 Claude Code `/sync-v1` 스킬
(`.claude/skills/sync-v1/SKILL.md`)에 있다.

## 스크립트 설정

```sync
base: 76d3b0b
exclude: firmware .github Chiptune_Buzzer I2C_Scanner
hold: GPS_DASH
```

- `base` — **동기화 기준 V1 커밋.** 이 커밋까지의 V1 변경은 V2에 반영됐다. 반영을 마치면
  `bash scripts/v1-sync.sh set-base`로 V1 HEAD로 올린다.
- `exclude` — V2 대상 아님 (V1 펌웨어 바이너리 `firmware/`, `.github/`, 테스트용 앱).
  웹 플래셔 `web/`·`tools/`는 V2에도 있어 apply로 반영한다. V1 `firmware/projects.json`·`clients.json`의 변경(설명·PC 클라이언트 버전)은
  V2 파일에 손으로 옮기고, 런처 번들은 esp-launcher에서 V2 보드(`deskstream_v2_c3`)로 따로 내보낸다.
- `hold` — 이식 보류 (GPS_DASH: 하드웨어 준비 후 BTN3 공유 처리 설계 필요).
- 위 목록에 없고 V2에도 없는 V1 폴더는 **미이식 앱**으로 표시된다 — 이식할지 먼저 정한다.

## 앱별 버전 대응표

V2 각 앱이 V1의 어느 버전에서 이식·동기화됐는지 기록한다. **2026-12-09부터 V1과 V2는 같은 앱에 같은 버전 번호를 쓴다** — 한쪽에서 바꾸면 다른 쪽에 반영하면서 같은 번호로 올리고, V2 전용 수정(핀·화면 계층)만 있을 때도 번호를 올린 뒤 V1에 "V2 전용 변경, V1 코드 변경 없음"으로 같은 번호를 맞춘다.

| 앱 | V1 기준 | V2 버전 |
|:--|:--|:--|
| DeskStreamCore → DeskStreamV2Core | 0.9.0 | 0.11.0 |
| OLED_Wide_test | 1.4.2 | 1.4.2 |
| Game_Of_Life | 1.3.0 | 1.3.0 |
| Universal_Timer | 1.5.0 | 1.5.0 |
| Hangeul_Clock | 2.12.1 | 2.12.1 |
| ENG_Clock | 1.2.1 | 1.2.1 |
| Chinese_Clock | 1.2.1 | 1.2.1 |
| World_Clock | 0.2.2 | 0.2.2 |
| Smart_Info_Station | 2.14.2 | 2.14.2 |
| Stats_Monitor 펌웨어 / PC 클라이언트 | 1.8.0 / 2.5.0 | 1.8.0 / 2.5.0 |
| Screen_To_OLEDs 펌웨어 / PC 스트리머 | 2.5.0 / 2.4.0 | 2.5.0 / 2.4.0 |
| Agent_Monitor 펌웨어 / PC 데몬 | 0.8.4 / 0.9.0 | 0.8.4 / 0.9.0 |
| DS_DECK | 1.7.0 | 1.7.0 |
| Sound_Visualizer_4_OLEDs | 3.7.1 | 3.7.1 |
| Wireless_Analyzer | 0.6.2 | 0.6.2 |
| Page_Turner | 1.2.1 | 1.2.1 |
| Desk_Runner | 0.6.1 | 0.6.1 |
| Morse_Trainer | 0.5.0 | 0.5.0 |
| Tune_Tempo | 0.2.1 | 0.2.1 |
| Tilt_Fluid | 0.4.1 | 0.4.1 |
| Tilt_Level | 0.4.0 | 0.4.0 |
| Air_Mouse | 0.7.1 | 0.7.1 |
| 웹 플래셔 (`web/`) | 1.10.0 | 1.11.0 |
| 런처 번들 (esp-launcher, 보드 `deskstream_v2_c3`) | 0.4.1 (`deskstream_c3`) | 0.4.1 |

- PC 쪽(`Stats_Monitor/client_py`, `Screen_To_OLEDs/` 파이썬, `Agent_Monitor/bridge_py`·`p0_spike`)은
  V1과 같은 파일이라 패치가 그대로 적용된다.
- `libraries/DeskStreamCore`는 V2에서 `libraries/DeskStreamV2Core`로 이름이 바뀌었고 화면 전송 계층이 다르다
  (스크립트가 경로를 바꿔 적용하지만 충돌이 많다 — 하나씩 판단한다).

## 반영 이력

| 날짜 | V1 커밋 범위 | 내용 |
|:--|:--|:--|
| 2026-11-17 | ~`69afbac` (v4.40.1) | 첫 이식 |
| 2026-11-19 | `69afbac`..`1779bab` (v4.42.0) | Agent_Monitor PC 데몬 0.8.0, Universal_Timer 1.3.0. `89ec08a`(v4.41.1)는 웹 플래셔만 바꿔 대상 아님 |
| 2026-11-20 | `1779bab`..`9c96d88` (v4.44.0) | Page_Turner 1.1.0 이식(V2 1.2.0). 라이브러리 README 변경은 V2 README "사용 중인 스케치"에 반영 |
| 2026-11-24 | `9c96d88`..`3913776` (v4.48.1) 중 일부 | 웹 플래셔 1.9.0·런처 연동(`a193d64`~`3913776`) → V2 웹 플래셔 1.10.0·런처 0.3.0(V2 보드)·V2Core 0.9.0. Agent_Monitor 0.8.1·0.8.2(`37bd8df`·`7cea10b`)는 아직이라 기준 커밋은 올리지 않음 |
| 2026-12-02 | `3913776`..`2061593` (v4.60.2) 중 공통 부분 | 앱 README 영문·한국어·GUIDE 분리(13개), 루트·라이브러리 README 두 벌, 라이선스, 웹 플래셔 1.9.1·1.10.0 → V2 1.11.0(번호는 V1과 같게), 런처 복귀 규칙. 새 앱 4개·Smart_Info_Station·Agent_Monitor는 앱별 PR로 진행 중이라 기준 커밋은 아직 올리지 않음 |
| 2026-12-02 | `3913776`..`2061593` (v4.60.2) 나머지 | Agent_Monitor PC 0.8.2, Smart_Info_Station 2.14.1(V2 2.12.0), 새 앱 Desk_Runner·Tune_Tempo·Tilt_Fluid·Morse_Trainer 이식·웹 플래셔/런처 등록, 문서 분리 마무리. GPS_DASH 2.8.0(`c3ab0d4`)은 보류 유지, Chiptune_Buzzer는 대상 아님. 기준 커밋을 `2061593`으로 올림 |
| 2026-12-05 | `2061593`..`633f689` (v4.61.0) | 새 앱 Tilt_Level 0.1.0 이식(V2 0.2.0, MPU SDA 8 / SCL 20), 웹 플래셔·런처 19번 등록(Morse_Trainer 20, OLED_Wide_test 21 — V1과 같게). Agent_Monitor PC 0.8.3·0.8.4(`9a53711`)는 V2에 먼저 반영됨. V1 `clients.json` 0.8.4는 V2가 이미 앞서 있어 대상 아님. 기준 커밋을 `633f689`로 올림 |
| 2026-12-05 | `633f689`..`39391ea` (v4.62.0) | PC 앱 자동 업데이트: Agent_Monitor PC 0.8.6(`4419ad0`), Stats_Monitor PC 2.5.0 · Screen_To_OLEDs PC 2.4.0(`39391ea`) — 파이썬 코드 V1과 동일, `firmware/clients.json` 버전 올림. Agent_Monitor 0.8.5(`bec3472`)는 V2 `2cbc7d5`와 같은 변경이라 문서만 맞춤. 펌웨어 변경 없음. 기준 커밋을 `39391ea`로 올림 |
| 2026-12-06 | `39391ea`..`1f50d62` (v4.63.0) | Tilt_Level 0.2.0 DMP(V2 0.3.0): 버스 코드만 V2(SDA 8 / SCL 20, 앱이 버스 생성), `waitIdle` 제거. 웹 플래셔 배포본 다시 빌드. 기준 커밋을 `1f50d62`로 올림 |
| 2026-12-06 | `1f50d62`..`fec4620` (v4.64.0) | Morse_Trainer 0.3.0 단어 맞추기 모드(V2 0.4.0): 앱 코드 그대로 적용, 충돌은 RELEASE_NOTES만. 웹 플래셔·런처 20번 배포본 다시 빌드. 기준 커밋을 `fec4620`으로 올림 |
| 2026-12-06 | `fec4620`..`3119f35` (v4.65.0) | 런처 0.4.1 목록 화면 Prev·길게 눌러 넘기기: esp-launcher `d7eeed6`을 V2 보드 `deskstream_v2_c3`로 다시 내보낸 번들, 런처 항목 갱신. 루트 GUIDE 설명은 V2 README 런처 절에 옮김. 기준 커밋을 `3119f35`로 올림 |
| 2026-12-06 | `3119f35`..`4b87b17` (v4.66.0) | 새 앱 Air_Mouse 0.1.0 이식(V2 0.2.0): 버스 코드만 V2(SDA 8 / SCL 20, 앱이 버스 생성), `waitIdle` 제거. 웹 플래셔·런처 14번 등록, 15~22 번호 밀림. 기준 커밋을 `4b87b17`로 올림 |
| 2026-12-07 | V1 작업 트리(미커밋) Morse_Trainer 0.3.1 | 빗금 0 표시(V2 0.4.1): 화면 코드 그대로 적용. V1 커밋 전이라 기준 커밋은 `4b87b17` 그대로 — V1 커밋 뒤 동기화에서 Morse_Trainer는 이미 반영됨 |
| 2026-12-09 | V2 → V1 역반영 (V1 v4.68.0) | Tilt_Level 0.3.1 화면 4 짧게 누름 안내 → V1 0.2.1, Agent_Monitor 펌웨어 0.8.1 서명 키 없음 안내 → V1 펌웨어 0.7.2. 핀 변경 없음, V2 전용(MPU 배선·V2Core 화면 수정·Tilt_Fluid 핀)은 제외. 기준 커밋은 그대로 |
| 2026-12-09 | `4b87b17`..`b497d50` (v4.68.0) | 점검: 이 범위는 모두 V2에서 온 변경(Air_Mouse 0.3.0 `f18b6d3`, Tilt_Level 0.2.1·Agent_Monitor 펌웨어 0.7.2 `b497d50`)이거나 이미 반영된 것(Morse_Trainer 0.3.1 `a56d92c`). 앱 코드 차이는 V2 하드웨어 부분(include, MPU 버스, `waitIdle`, 키 핀 상수)뿐. 소스 변경 없이 기준 커밋을 `b497d50`으로 올림 |
| 2026-12-09 | `b497d50`..`81ab0ec` 버전 번호 통일 (V1 v4.69.0 · V2 v0.27.0) | 양쪽 같은 앱에 같은 버전 번호를 쓰기로 함. 앱마다 높은 쪽 번호로 맞춤: V1 19개 앱을 V2 번호로 올리고(코드 변경 없음), V2 Smart_Info_Station 2.12.0 → 2.14.1. GPS_DASH는 V1에만 있어 그대로. 라이브러리(DeskStreamCore / DeskStreamV2Core)·웹 플래셔·런처는 대상 아님. V1 펌웨어 9개 다시 빌드. 기준 커밋을 `81ab0ec`로 올림 |
| 2026-12-09 | `81ab0ec`..`64914b6` (v4.70.0) | Air_Mouse 0.4.0 가상 커서(V2 0.4.0): 앱 코드 그대로 적용, 충돌은 README.md·RELEASE_NOTES만. 핀 변경 없음. 웹 플래셔·런처 14번 배포본 다시 빌드. 기준 커밋을 `64914b6`으로 올림 |
| 2026-12-09 | `64914b6`..`e345907` (v4.71.0) | Air_Mouse 0.5.0 듀얼 모니터·위치 추정(V2 0.5.0): 앱 코드 그대로 적용, 충돌은 config.h(V2 핀 주석 옆 상수 블록)·README·RELEASE_NOTES만. 핀 변경 없음. 웹 플래셔·런처 14번 배포본 다시 빌드. 기준 커밋을 `e345907`로 올림 |
| 2026-12-09 | `e345907`..`5658f1d` (v4.72.0) | Air_Mouse 0.6.0 모니터 해상도·배치 설정(V2 0.6.0): 앱 코드 그대로 적용, 충돌은 config.h 상수 블록·README만. 핀 변경 없음. 웹 플래셔·런처 14번 배포본 다시 빌드. 기준 커밋을 `5658f1d`로 올림 |
| 2026-12-09 | `5658f1d`..`6ee70f0` (v4.73.0) | Agent_Monitor 펌웨어 0.8.2 · PC 데몬 0.8.7 화면 자동 꺼짐(V2 v0.31.0): 앱 코드 그대로 적용, 충돌은 agent_state.h 주석·RELEASE_NOTES만. 핀 변경 없음. 웹 플래셔·런처 배포본·clients.json 갱신 |
| 2026-12-09 | `6ee70f0`..`7a19a68` (v4.74.0) | Agent_Monitor PC 데몬 0.8.8 트레이 메뉴 화면 자동 꺼짐(V2 v0.32.0): 충돌 없이 적용, clients.json 갱신. 펌웨어 그대로 |
| 2026-12-11 | `7a19a68`..`d215a37` (v4.75.0·v4.76.0 코드 리뷰 반영 1·2차) | DeskStreamCore 0.8.0·0.9.0 → **DeskStreamV2Core 0.11.0**: 기본 밝기 10, 부저 스레드 안전, WiFi 오프라인 시작, 앱별 BLE 본딩, `ScreenSleep`·`setPower`, `Mpu6050`(V2는 `begin(sda, scl, …)`이 센서 전용 HW I2C 버스를 만들고 장치를 한 번 붙여 둠 — V1의 화면 버스 공유·`addExtraDevice`는 가져오지 않음), `returnToLauncher` 삭제. 앱 20종 V1과 같은 번호로 올림(Tilt_Level 0.4.0·Tilt_Fluid 0.3.0·Morse_Trainer 0.5.0·Universal_Timer 1.5.0·Game_Of_Life 1.3.0·Air_Mouse 0.6.2·Screen_To_OLEDs 2.5.0·Stats_Monitor 1.8.0 등). 충돌은 README·RELEASE_NOTES·버전 문자열, MPU 세 앱의 버스 부분(V2 핀 `kMpuSdaPin`/`kMpuSclPin` 유지, `waitIdle()` 제외), Morse 키 핀(ds_board 상수 유지). GPS_DASH(보류)·DS_DECK 제외. 웹 플래셔·런처 배포본 20종 다시 빌드, `clients.json` PC 앱 0.8.9 |
| 2026-12-11 | `d215a37`..`e02a094` (v4.77.0) | Agent_Monitor PC 0.9.0 · 펌웨어 0.8.4 — 사용량 "로그인 필요" 안내(LOGIN NEEDED)·트레이 메뉴 "Claude 로그인". 파이썬 코드 V1과 동일, 펌웨어 코드 변경 V1과 동일(핀 무관). 기준 커밋을 `e02a094`로 올림 |
| 2026-12-11 | `e02a094`..`2265242` (v4.78.0) | Tilt_Fluid 0.4.0: MPU-6050이 없으면 무작위 가상 중력 데모. V2는 센서 전용 버스라 `display.waitIdle()` 없이 반영 (V2 v0.35.0) |
| 2026-12-12 | `2265242`..`76d3b0b` (v4.78.1) | Tilt_Fluid 0.4.1: 화면 자동 꺼짐에 프레임 시각 now를 넣어 MPU 보드 화면 깜빡임 수정. 충돌 없이 적용 (V2 v0.35.1) |
| 2026-12-15 | V2 → V1 역반영 (V2 v0.36.0) | Air_Mouse 0.7.1 각도 = 위치·SCALE·설정 저장 수정·드래그(V2 보드에서 실기 시험). V1에는 앱 코드를 그대로 옮기고 V2 전용(MPU 버스·핀, V2Core include)은 V1 것 유지. 기준 커밋은 그대로 |
