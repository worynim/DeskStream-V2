# DeskStream V2 Release Notes

## [v0.36.0] - 2026-12-15
### 🎯 에어 마우스 0.7.1 — 각도 = 위치 (V1에 역반영)
- 장치 앞이 가리키는 방향(요·피치)으로 커서 위치를 바로 정한다. 위아래는 중력 기준 절대 각도라 오차가 쌓이지 않는다. 주 모니터 위에서는 절대 좌표, 다른 모니터 쪽과 드래그는 이동량으로 보낸다. 화면 3 = 지금 방향을 주 모니터 가운데로.
- 손에 들고 천천히 돌리는 것을 자이로 바이어스로 배워 좌우가 흐르던 문제 수정, 드래그 수정, 설정 SCALE(맥 배율 재기) 추가, 설정이 저장되지 않던 버그 수정.
- 웹 플래셔: Air_Mouse 0.7.1 배포본. V2 보드(맥)에서 실기 확인, 호스트 테스트 통과.

## [v0.35.1] - 2026-12-12
### 🐛 기울기 유체 0.4.1 — MPU-6050이 달린 보드에서 화면 깜빡임 수정 (V1 v4.78.1 반영)
- 기울이거나 버튼을 누를 때 화면 자동 꺼짐 시계에 프레임 시각보다 늦은 `millis()`를 넣어, 같은 프레임의 꺼짐 검사에서 화면이 바로 꺼졌다가 다시 켜지기를 반복했다(0.3.0부터). 프레임 시각 하나로 넣도록 고쳤다. V1 보드 실기 확인, V2 보드 실기 확인 대기.
- 웹 플래셔: Tilt_Fluid 0.4.1 배포본.

## [v0.35.0] - 2026-12-11
### 💧 기울기 유체 0.4.0 — MPU-6050이 없으면 데모 (V1 v4.78.0 반영)
- 센서가 없으면 부팅 때 화면 1에 `DEMO (NO MPU)`를 띄우고, 가상 중력을 x·y 모든 방향으로 무작위로(1~5초마다 새 방향·세기 0.5~1g) 바꿔 물이 출렁인다. 데모의 기울기 변화는 활동으로 치지 않아 5분 뒤 화면이 꺼진다.
- 웹 플래셔: Tilt_Fluid 0.4.0 배포본, 안내 문구에 데모 동작 추가. 호스트 테스트 통과, V2 보드 실기 확인 대기 (V1 보드에서 데모 동작 확인).

## [v0.34.0] - 2026-12-11
### 🔑 AI 에이전트 모니터 PC 앱 0.9.0 · 펌웨어 0.8.4 (V1 v4.77.0 반영)
- Claude Code 로그인이 끝나 사용량을 조회할 수 없으면 트레이 상태에 `사용량: Claude 로그인 필요`, 장치 사용량 화면에 `LOGIN NEEDED` 를 띄운다. 다시 로그인하면 저절로 사라진다.
- 트레이 메뉴 **Claude 로그인**: 새 터미널 창에서 `claude auth login` 을 실행한다 (로그인은 브라우저에서).
- 웹 플래셔: Agent_Monitor 펌웨어 0.8.4, PC 앱 0.9.0 (`clients.json`).

## [v0.33.0] - 2026-12-11
### 🛠️ 코드 리뷰 반영 1·2차 (V1 v4.75.0·v4.76.0 반영) — DeskStreamV2Core 0.11.0, 화면 자동 꺼짐, MPU-6050 공용 드라이버
- **DeskStreamV2Core 0.11.0** (V1 DeskStreamCore 0.8.0·0.9.0): 기본 밝기 10, 부저 스레드 안전, 저장된 WiFi 실패 시 포털 대신 오프라인 시작·1분마다 재접속,
  앱별 BLE 본딩 저장소·고정 랜덤 주소, 화면 자동 꺼짐 `ds::ScreenSleep` + `DisplayCore::setPower()`, MPU-6050 공용 드라이버 `ds::Mpu6050`,
  `returnToLauncher()` 삭제. V2의 `Mpu6050::begin(sda, scl, …)`은 센서 전용 HW I2C 버스(SDA 8 / SCL 20)를 만들고 장치를 한 번 붙여 둔다
  (V1의 화면 버스 공유 부분은 V2에 해당 없음). 호스트 테스트 12종 통과.
- **화면 자동 꺼짐 5분**: Tilt_Level 0.4.0(기울기도 활동, REL 자세 바뀌면 자동 해제), Tilt_Fluid 0.3.0(기울기도 활동, 부팅 디버그 제거),
  Morse_Trainer 0.5.0(키 입력도 활동), Universal_Timer 1.5.0(카운트다운·알람 중 유지, 알람 시점·일시정지 잔여 시간 수정, TimerLogic 테스트).
- **Game_Of_Life 1.3.0** 멈춘 패턴 3분 뒤 화면 끔·메모리 검사, **Air_Mouse 0.6.2** MOVED 안내·쥐는 방향 코드 정리,
  **Screen_To_OLEDs 펌웨어 2.5.0** WiFi 끊김 시 재부팅 대신 재접속·청크 검사, **Stats_Monitor 펌웨어 1.8.0** NimBLE·잠금,
  **World_Clock 0.2.2·Wireless_Analyzer 0.6.2** 기본 밝기 10, **Page_Turner 1.2.1·Air_Mouse** 앱별 BLE 본딩(에어 마우스는 다시 페어링 필요),
  **Agent_Monitor** 펌웨어 0.8.3·PC 앱 0.8.9(확인된 장치만 열기, `clients.json`).
- 나머지 앱(시계 3종·Smart_Info_Station·Sound_Visualizer·Tune_Tempo·Desk_Runner·OLED_Wide_test)은 V2Core 0.11.0으로 다시 빌드하고 V1과 같은 번호로 올렸다.
- V1 `d215a37` 반영. 핀 변경 없음 — MPU 세 앱은 V2 핀(`kMpuSdaPin`/`kMpuSclPin`)을 그대로 쓰고 V1의 `waitIdle()`은 뺐다. GPS_DASH(보류)·DS_DECK 제외.
- 웹 플래셔·런처 배포본 20종 다시 빌드, `--check` 통과. 실기 확인 대기.

## [v0.32.0] - 2026-12-09
### 🖱️ AI 에이전트 모니터 PC 앱 0.8.8 — 트레이 메뉴에서 화면 자동 꺼짐 시간 고르기 (V1 0.8.8 반영)
- **Agent_Monitor** PC 데몬 0.8.8: 트레이 메뉴 **화면 자동 꺼짐**(끄지 않음·5·10·30·60분)으로 설정 파일 `[device] screen_off`를 고쳐 쓰고 장치에 바로 반영한다. 펌웨어는 0.8.2 그대로.
- V1 `7a19a68`(v4.74.0)을 충돌 없이 적용, `clients.json` PC 앱 0.8.8. 파이썬 테스트 통과.

## [v0.31.0] - 2026-12-09
### 💤 AI 에이전트 모니터 0.8.7 — 변화가 없으면 화면 자동 끄기 (펌웨어 0.8.2, V1 0.8.7 반영)
- **Agent_Monitor** 펌웨어 0.8.2 · PC 데몬 0.8.7: 세션 상태(세션 생김·없어짐·상태 종류) 변화와 버튼 입력이 설정 시간 동안 없으면 OLED 4장을 끈다(OLED 번인 방지).
  변화·알림·새 승인 요청·PC 연결 변화·버튼 누름이 있으면 다시 켜고, 켜는 누름은 동작하지 않는다. 승인 화면도 끈다.
  시간은 PC 설정 파일 `[device] screen_off`(분, 기본 10, 0 = 끄지 않음), 장치 NVS에 저장. 밝기 1% = contrast 1(이전 3).
- V1 `6ee70f0`(v4.73.0)의 앱 코드를 그대로 적용했다(`setPowerSave`는 V2 화면에서도 그대로 동작). 핀 변경 없음.
  웹 플래셔·런처 배포본 `firmware/Agent_Monitor/` 0.8.2(앱 914,576 → 915,200 B), `clients.json` PC 앱 0.8.7, `--check` 통과(22개).
  호스트·파이썬 테스트 통과, 실기 확인 대기.

## [v0.30.0] - 2026-12-09
### ✨ 에어 마우스 0.6.0 — 모니터 해상도·배치 설정, 가운데로 = 주 모니터 가운데 (V1 0.6.0 반영)
- **Air_Mouse** 0.6.0: 0.5.0 SCREENS(1920×1080 × 모니터 수 가정)가 실제 배치와 달라 커서가 멈추거나 보정이 안 되던 문제(실사용 피드백).
  설정을 LEFT·RIGHT 모니터 해상도(FHD/2K/4K, 세로 `V`, NONE)·MAIN(주 모니터)·ALIGN(세로 정렬)으로 바꿨다(기본 FHD 한 대).
  위치 추정이 두 모니터 직사각형을 따르고, 다른 모니터로는 세로로 겹치는 높이에서 넘어가게 보낸다. 화면 3은 절대 좌표 한 번으로 주 모니터 가운데.
- V1 `5658f1d`(v4.72.0)의 앱 코드를 그대로 적용했다. 핀·I2C 버스 코드(SDA 8 / SCL 20)는 V2 그대로. 호스트 테스트 통과, 실기 확인 대기.

## [v0.29.0] - 2026-12-09
### ✨ 에어 마우스 0.5.0 — 듀얼 모니터: 이동량 방식 + 커서 위치 추정 (V1 0.5.0 반영)
- **Air_Mouse** 0.5.0: 0.4.0 절대 좌표는 맥에서 주 모니터를 빠져나가지 못하고 드래그가 안 됐다(실사용 피드백). 이동·버튼을 모두 상대 리포트로 보내고,
  장치가 바탕화면(모니터 SCREENS대 × 1920×1080 가정) 위 커서 위치를 추정해 화면 끝을 넘은 이동을 제한 없이 쌓았다가 되돌아올 때 상쇄한다.
  화면 3은 왼쪽 위 끝으로 민 뒤 바탕화면 가운데로 되돌리고 추정을 다시 맞춘다. 보고서 맵은 그대로라 다시 페어링하지 않아도 된다.
- 설정: SCREENS(1~3, 기본 2) 추가, GRIP(END 1 고정)·CURSOR 삭제, SPEED 1~20, ACCEL 기본 OFF(NVS 키 `accel2`). 시리얼 `[BTN]`·`[CUR]`.
- V1 `e345907`(v4.71.0)의 앱 코드를 그대로 적용했다. 핀·I2C 버스 코드(SDA 8 / SCL 20)는 V2 그대로. 호스트 테스트 통과, 실기 확인 대기.

## [v0.28.0] - 2026-12-09
### ✨ 에어 마우스 0.4.0 — 가상 커서 (V1 0.4.0 반영)
- **Air_Mouse** 0.4.0: 커서가 화면 끝에 막혀도 손은 더 돌아가서 되돌아올 때 손 방향과 커서가 어긋나던 문제(실사용 피드백).
  설정 CURSOR=ABS(기본)에서 장치가 커서 위치를 직접 계산해 절대 좌표로 보내고, 화면 밖으로 최대 화면 폭의 1/4까지 가상 위치를 따라간다.
  `REL`은 이전 상대 이동. 설정 이름 CENTER → CURSOR, EDGE → REL(저장값 그대로). 시리얼 `[CUR]`.
- V1 `64914b6`(v4.70.0)의 앱 코드를 그대로 적용했다. 핀·I2C 버스 코드(SDA 8 / SCL 20)는 V2 그대로. 호스트 테스트 통과, 실기 확인 대기.
- 웹 플래셔·런처 14번 배포본 다시 빌드(앱 734,352 → 735,408 B), `--check` 통과(22개).

## [v0.27.0] - 2026-12-09
### 🔢 앱 버전 번호를 V1과 같게
- 앞으로 V1과 V2는 같은 앱에 같은 버전 번호를 쓴다. 지금까지는 V2가 따로 번호를 올려 대부분 한 단계 앞서 있었다.
- 앱마다 높은 쪽 번호로 맞췄다. V2에서 바뀐 앱은 **Smart_Info_Station** 2.12.0 → 2.14.1(코드 변경 없음, 내용은 이미 V1 2.14.1과 같음) 하나다.
  나머지 19개 앱은 V1 쪽 번호를 V2와 같게 올렸다(V1 v4.69.0).
- `V1_SYNC.md` 대응표와 `/sync-v1` 스킬의 버전 규칙을 "같은 번호"로 고쳤다.

## [v0.26.2] - 2026-12-07
### 🐛 수평계 0.3.1 — BTN4 짧게 누름 무반응 (실기 피드백)
- **Tilt_Level** 0.3.1: 실기에서 BTN4가 동작하지 않는 것처럼 보였다. 핀·I2C 문제가 아니라 BTN4는 길게 = 보정만 있고 짧게 누름은
  버려지고 있었다. 이제 짧게 누르면 삐 소리와 함께 화면 4에 `Hold 1 sec / to calibrate`를 1.5초 보여 준다.
  웹 플래셔·런처 19번 배포본을 다시 빌드한다.

## [v0.26.1] - 2026-12-07
### 🐛 모스 부호 연습기 0.4.1 — 숫자 0을 빗금 0으로 (V1 0.3.1 반영)
- **Morse_Trainer** 0.4.1: 숫자 0과 글자 O를 구분하도록 문제 글자·단어·풀이 글·레벨 글자 목록에서 0에 사선을 긋는다(큰 글꼴 2px, 반전 칸 안에서도). 점수·속도 숫자는 그대로.
- V1 0.3.1은 사용자 Mac의 V1 작업 트리에만 있고 아직 커밋 전이라 `V1_SYNC.md` 기준 커밋(`4b87b17`)은 그대로 두었다. V1에서 커밋하면 다음 동기화 때 이미 반영된 변경으로 처리한다.
- 웹 플래셔·런처 20번 배포본을 다시 빌드한다. 호스트 테스트 통과. **실기 확인 대기.**

## [v0.26.0] - 2026-12-06
### ✨ 에어 마우스 0.3.0 — 화면 글자 세로 표시 (사용자 요청)
- **Air_Mouse** 0.3.0: 손에 쥐고 쓰는 앱이라 네 화면을 세로(64×128)로 돌렸다. 화면 1 쪽이 글자의 위(Page_Turner와 같은 `U8G2_R1`).
  위아래 방향 수정(0.2.1)도 함께 들어 있다. 웹 플래셔·런처 14번 배포본을 0.3.0으로 빌드한다. 실기 확인 대기.

## [v0.25.1] - 2026-12-06
### 🐛 에어 마우스 0.2.1 — 커서 위아래 방향 반대 수정 (실기 피드백)
- **Air_Mouse** 0.2.1: 실기에서 커서 위아래가 반대로 움직였다(좌우는 정상). END 1·END 4 쥐기의 앞 방향 센서 축을 서로 바꿔
  화면 1 쪽 = 센서 -x로 고쳤다. BACK 쥐기는 그대로(실기 확인 필요). V1 0.1.0에도 같은 가정이 있다.
- 웹 플래셔·런처 14번 배포본을 다시 빌드한다. 호스트 테스트 통과.

## [v0.25.0] - 2026-12-06
### ✨ 에어 마우스 0.2.0 — 새 프로젝트, 웹 플래셔·런처 14번 (V1 v4.66.0 반영)
- **Air_Mouse** 0.2.0 (V1 0.1.0 `4b87b17`): 보드를 손에 쥐고 흔들어 PC 커서를 움직이는 BLE HID 마우스 "DS Air Mouse".
  MPU-6050 자이로 + 중력 추적 요·피치, 화면 1 왼쪽 클릭(드래그) / 2 오른쪽 / 3 커서 가운데로 / 4 설정(속도·가속·쥐는 방향·가운데 방식, NVS `airmouse`).
  50ms 지연 버퍼 + 버튼 누름·뗌 때 버리고 150ms 멈춤(클릭 흔들림 막기), 켤 때 자이로 보정, 내려놓으면 멈춤.
- V2 차이는 버스뿐: MPU는 Tilt_Fluid·Tilt_Level과 같은 SDA GPIO 8 / SCL GPIO 20, 앱이 HW I2C 버스를 만든다. V1의 `display.waitIdle()` 대기는 뺐다.
  파티션(`partitions.csv`, huge_app)·`build_opt.h`(NimBLE)는 V1·Page_Turner와 같다.
- 웹 플래셔·런처 번호를 V1과 맞췄다: 14 에어 마우스, 사운드 비주얼라이저~OLED_Wide_test는 15~22. 밀린 프로젝트 README 번호도 고쳤다.
- 호스트 테스트 통과. **실기 확인 대기.** `V1_SYNC.md` 기준 커밋을 V1 `4b87b17`(v4.66.0)로 올렸다.

## [v0.24.0] - 2026-12-06
### ✨ 런처 0.4.1 — 목록 화면 Prev 버튼·누르고 있으면 계속 넘기기 (V1 v4.65.0 반영)
- **런처 0.4.1** (esp-launcher `d7eeed6`, V2 보드 `deskstream_v2_c3`): 목록 화면(Firmware 등)에서 BTN1(GPIO 3)이 **Prev**가 되어
  네 버튼이 Prev · Next · Select · Back. 패널 아래 반전 막대에 "Prev" 표시(목록 줄은 한 줄 줄어듦).
  Prev·Next를 누르고 있으면 0.4초 뒤부터 150ms 간격으로 계속 넘어가고 60ms까지 빨라진다. 목록 끝과 처음은 이어진다.
  메인 메뉴·메시지 화면은 그대로이고, BTN1을 누른 채 부팅해 들어온 경우엔 뗄 때까지 넘어가지 않는다.
- `firmware/Launcher/` 번들을 0.4.1로 바꾸고 `projects.json`·manifest·런처 목록의 런처 항목을 갱신했다. 기기에서는 **Info → Update** 로 받는다(설치된 앱은 지워짐).
- **실기 확인 대기.** `V1_SYNC.md` 기준 커밋을 V1 `3119f35`(v4.65.0)로 올렸다.

## [v0.23.0] - 2026-12-06
### ✨ 모스 부호 연습기 0.4.0 — 단어 맞추기 모드 (V1 v4.64.0 반영)
- **Morse_Trainer** 0.4.0 (V1 0.3.0 `fec4620`): 새 모드 WORDS — 단어를 글자별로 채점(맞음 → 다음 글자, 틀림 → X·정답 부호, 같은 글자 다시).
  모드 순서 FREE → PRACTICE → WORDS → SETUP. WORD LV 1~5(NVS `wordlv`): 2~3글자 / 4글자 / 5글자 / 6~7글자 / 무전 약어·Q부호.
  AUTO LV가 켜져 있으면 최근 10단어 중 8개면 WORD LV +1. `word_list`·`word_practice`(순수 C++).
- V1 앱 코드가 그대로 적용됐다 (V2 핀·화면 코드는 바뀐 곳 없음).
- 웹 플래셔·런처 20번 배포본을 다시 빌드했다 (projects.json 0.4.0, 설명에 단어 모드). 수평계 19번 0.3.0 배포본도 함께 빌드.
- 호스트 테스트 5종(test_words 추가) 통과. **실기 확인 대기.** `V1_SYNC.md` 기준 커밋을 V1 `fec4620`(v4.64.0)으로 올렸다.

## [v0.22.0] - 2026-12-06
### ✨ 수평계 0.3.0 — DMP로 기울기 읽기 (V1 v4.63.0 반영)
- **Tilt_Level** 0.3.0 (V1 0.2.0 `1f50d62`): MPU-6050 DMP(i2cdevlib MotionApps 2.0 펌웨어, MIT, `dmp_image.h`) 쿼터니언으로 기울기를 읽어
  손에 들고 움직이거나 톡 쳐도 기포가 덜 튄다. 켤 때 MPU 리셋 → 약 1초 가만히 자이로 오프셋 → DMP 펌웨어 쓰고 확인 → 50Hz.
  시작 직후엔 가속도 필터 값을 보이다 두 값이 맞으면 DMP로 넘어간다. DMP를 못 올리면 가속도만 쓰고 `NO DMP`.
- V2 차이는 버스뿐: MPU는 그대로 SDA GPIO 8 / SCL GPIO 20, 앱이 HW I2C 버스를 만든다. V1의 `display.waitIdle()` 대기는 뺐다.
- 웹 플래셔·런처 19번 배포본을 다시 빌드했다 (projects.json 0.3.0, 설명에 "켤 때 1초 가만히").
- 호스트 테스트 95개 통과. **실기 확인 대기.** `V1_SYNC.md` 기준 커밋을 V1 `1f50d62`(v4.63.0)로 올렸다.

## [v0.21.1] - 2026-12-05
### 🔄 PC 앱 자동 업데이트 — V1 v4.61.1 · v4.62.0 반영 (펌웨어 변경 없음)
- **Agent_Monitor PC 0.8.6** (V1 `4419ad0`), **Stats_Monitor PC 2.5.0** · **Screen_To_OLEDs PC 2.4.0** (V1 `39391ea`):
  켤 때와 하루 한 번 웹 플래셔 `clients.json`에서 최신 버전을 확인하고, 더 높으면 GitHub Release 실행 파일을 받아 SHA-256 대조 후 바꾸고 다시 시작한다 (`updater.py`, 세 앱 공용 복사본).
  트레이 메뉴·창에 **업데이트 확인** 추가. 이 기능이 없는 이전 버전은 한 번 직접 받아야 한다.
- PC 파이썬 코드는 V1과 동일하고 실행 파일은 V1 저장소 Release를 같이 쓴다. 자동 업데이트는 V1 웹 플래셔의 `clients.json`을 읽는다 (같은 실행 파일이라 결과는 같음).
- V2 `firmware/clients.json` 버전을 0.8.6 · 2.5.0 · 2.4.0으로 올렸다 (웹 플래셔 다운로드 버튼).
- Agent_Monitor 0.8.5(V1 `bec3472`)는 V2 `2cbc7d5`와 같은 변경이라 문서만 맞췄다. `V1_SYNC.md` 기준 커밋을 V1 `39391ea`(v4.62.0)로 올렸다.
- Agent_Monitor 파이썬 테스트 97개 통과. 실제 macOS · Windows에서 앱 바꿔 끼우기는 미확인.

## [v0.21.0] - 2026-12-05
### ✨ 수평계 0.2.0 — V1 v4.61.0 반영, 웹 플래셔·런처 19번 등록
- 새 프로젝트 **Tilt_Level** 0.2.0 (V1 0.1.0 `633f689`): MPU-6050 디지털 수평계. 세우면 화면 4개(+틈 24px×3)를 긴 유리관으로 쓰는 막대 수평계,
  눕히면 원형 기포 + X·Y 각도. 화면 1 보기 / 2 HOLD / 3 기준 0 / 4 길게 180° 두 번 재기 보정(NVS `tiltlevel`).
- MPU-6050은 Tilt_Fluid 0.2.1과 같은 배선: **SDA GPIO 8(NeoPixel 선) / SCL GPIO 20(GPS 포트 RX 선)**, GPS 모듈은 뺀다. BTN3(GPIO 21)는 그대로 쓴다.
- 번호는 V1과 같게: 19 Tilt_Level, **Morse_Trainer 19 → 20, OLED_Wide_test 20 → 21**. 루트 README 표·웹 플래셔 프로젝트 수(20), AI_GUIDE·HARDWARE·라이브러리 README 갱신.
- 배포본 `firmware/Tilt_Level/` (esp32 core 3.3.12, `CDCOnBoot=cdc`, 앱 457,968 B, 파티션 default). manifest 병합·런처 목록 재생성.
- `tools/collect-firmware.mjs --project <id>`가 기존 manifest에 병합하고 런처 목록도 다시 만든다 (전에는 그 프로젝트 하나만 남은 manifest를 썼다).
- `V1_SYNC.md` 기준 커밋을 V1 `633f689`(v4.61.0)로 올렸다.
- 호스트 테스트 49개 통과. **실기 확인 대기.**

## [v0.20.1] - 2026-12-04
### 🐛 화면 초기화 수정(DeskStreamV2Core 0.10.1) — 웹 플래셔 앱 19개 다시 빌드
- `DeskStreamV2Core` v0.10.1: RESET·플래시 직후 OLED4가 비거나 상하좌우가 뒤집혀 나오던 문제(초기화·페이지 전송 누락),
  0.96" SSD1306 패널을 켤 때 오른쪽 끝 2픽셀 세로 노이즈. 자세한 내용은 라이브러리 RELEASE_NOTES.
- Smart_Info_Station·Page_Turner: 방향(seg/com)·화면 켜기 명령을 두 번 보낸다 (앱 버전은 그대로).
- **배포본**: 앱 19개를 esp32 core 3.3.12로 다시 export해 `firmware/`·manifest·런처 목록을 갱신했다 (`--check` 통과, 파티션 표는 그대로).
  부트로더가 다르던 5개(Desk_Runner·Morse_Trainer·Smart_Info_Station·Tilt_Fluid·Tune_Tempo)도 다른 앱과 같은 부트로더가 됐다.
  가장 큰 앱은 Smart_Info_Station 1,430,673 B(런처 ota_0 1,572,864 B의 91%).
- **실기 확인**: Morse_Trainer — 4화면 응답, 0.96" 노이즈 사라짐. 나머지 앱은 빌드만 확인했다.

## [v0.20.0] - 2026-12-02
### 🧩 V1 v4.60.2까지 전부 반영 — 새 프로젝트 4개 · 앱 업데이트 2개 (실기 확인은 PCB 도착 후)
- **새 프로젝트** (앱별 PR #2·#3·#4·#6에서 이식, 이번에 웹 플래셔·런처 등록):
  - 15 **Tune_Tempo** 0.2.0 (V1 0.1.5) — 튜너 & 메트로놈. 마이크 GPIO 4(`ds::kMicAdcChannel`), 박자 LED는 NeoPixel(GPIO 8).
  - 17 **Desk_Runner** 0.6.0 (V1 0.5.0) — 원버튼 러너 게임, 칩튠 배경음악.
  - 18 **Tilt_Fluid** 0.2.0 (V1 0.1.0) — MPU-6050을 **GPS 포트(SDA 20 / SCL 21) HW I2C**에 연결(GPS 모듈 제거), 화면 3 버튼은 안 씀, 흔들기 = 화면 2 길게.
  - 19 **Morse_Trainer** 0.3.0 (V1 0.2.1) — 모스 부호 연습기. BTN3(GPS 공유)은 키로 쓰지 않음.
- **업데이트**: Smart_Info_Station 2.12.0 (V1 2.14.1, PR #7), Agent_Monitor PC 데몬 0.8.2 (V1 0.8.1·0.8.2, PR #1 — 펌웨어 0.8.0 그대로).
  웹 플래셔 PC 앱 다운로드도 Agent_Monitor 0.8.2로 (`firmware/clients.json`).
- **배포본**: 위 5개 앱을 클라우드에서 esp32 core 3.3.4로 빌드해 `firmware/`에 넣고 manifest·런처 목록을 갱신했다 (20개, `--check` 통과).
  앱 크기 — Smart_Info_Station 1,413,216 B(가장 큼, 런처 ota_0 1,572,864 B의 90%), Tune_Tempo 1,054,528 B, Morse_Trainer 1,006,400 B,
  Desk_Runner 1,004,880 B, Tilt_Fluid 996,480 B. 나머지 15개 배포본은 그대로다. 로컬에서 다시 export하면 바이너리가 조금 달라질 수 있다.
- **문서**: Smart_Info_Station·Agent_Monitor·Morse_Trainer도 영문/한국어 두 벌(+ GUIDE)로. 새 앱 README의 설치 안내를 웹 플래셔 번호로,
  루트 README 두 벌 표·프로젝트 수(19), 라이브러리 README "사용 중인 스케치", AI_GUIDE(사용 예, GPS 포트 I2C 센서) 갱신.
- `V1_SYNC.md` 기준 커밋을 V1 `2061593`(v4.60.2)로 올렸다.
- **실기 확인 대기**: 새 앱 4개와 Smart_Info_Station 2.12.0은 빌드·호스트 테스트까지만 확인했다. V2 PCB가 오면 확인한다.

## [v0.19.0] - 2026-12-02
### 📝 V1 문서·웹 플래셔·런처 규칙 반영 (V1 `9c96d88`..`2061593` 중 공통 부분)
- **문서 두 벌 + 상세 가이드** (V1 `4ba8384`·`a608f6d`): 앱 13개의 README를 영문 `README.md`·한국어 `README.ko.md`(짧게: 기능·조작·설치)와
  `GUIDE.md`·`GUIDE.ko.md`(하드웨어·파일 구성·빌드·테스트)로 나눴다. V1 문서를 바탕으로 V2 핀·SH1106·4버스 BitBang·빌드 보드·웹 플래셔 주소를 맞췄고,
  V2에 없는 `PLAN.md` 링크는 V1 저장소를 가리킨다. Smart_Info_Station·Agent_Monitor는 각 동기화가 끝난 뒤 나눈다.
- 루트 `README.md`(영문)·`README.ko.md`, `libraries/DeskStreamV2Core/README.md`(영문)·`README.ko.md`로 나눴다. 라이선스(소프트웨어 MIT · 하드웨어 CERN-OHL-S-2.0, V1 `4c191a2`) 파일과 README 절 추가.
- **웹 플래셔 1.11.0** (V1 1.9.1·1.10.0, `90a1d51`): 프로젝트 번호(**V1과 같은 번호**, 런처 00)·런처 묶음 분리·README 링크 언어 연동.
  `firmware/projects.json` 의 `order` 를 V1 번호로 바꾸고 `manifest.json`·`manifest.launcher.json` 을 다시 만들었다 (바이너리는 그대로, `--check` 통과).
- **런처 복귀 규칙** (V1 `a092106`·`2061593`): 런처로 가는 길은 USB를 뺐다가 BTN1을 누른 채 연결(또는 리셋)하고 2초 유지뿐이다.
  앱에서 버튼으로 `ds::returnToLauncher()`를 부르지 않는다 — 루트 README·AI_GUIDE §5.8·런처 설명 반영.
- `AI_GUIDE.md`: 앱 크기 상한 1.5MB(런처 ota_0), §3.1 하드웨어 설계 메모(화면 = 버튼, 화면 틈, 밝기, 빈 핀 없음), 문서 두 벌·번호 규칙·수집 스크립트 주의 (V1 `33e35e5`를 V2에 맞춤).
- 코드 변경 없음 — 펌웨어 재빌드·실기 확인 불필요. 웹 플래셔는 `npm run build` 확인.

## [v0.18.0] - 2026-11-24
### 🖥️ SSD1306 OLED 지원 — BTN2+RESET으로 종류 전환
- `DeskStreamV2Core` v0.10.0: OLED 종류(SH1106 / SSD1306)를 NVS `ds_board`/`oled`에 저장하고 열 보정(2 / 0)을 정한다.
  **BTN2를 누른 채 RESET 하고 2초 유지**하면 종류가 바뀌어 저장되고 4화면에 표시된다. 저장값이 없으면 SH1106(지금까지와 같음).
  딥슬립 깨우기·소프트웨어 재시작에서는 바뀌지 않는다.
- 런처 0.4.0 (esp-launcher `deskstream_v2_c3`): 같은 NVS 값을 읽어 SSD1306이면 SSD1306 방식으로 구동한다 (런처 안에서는 바꾸지 않음).
- 웹 플래셔 펌웨어 15개를 라이브러리 0.10.0으로 다시 빌드했다 (앱 버전은 그대로).
- 호스트 테스트 `test_panel_type` 추가(10/10 통과). 실기 확인(SH1106 보드, OLED_Wide_test) — BTN2+RESET 2초로 전환·표시·저장,
  다시 바꾸면 복귀, 런처도 저장한 종류를 따름.

## [v0.17.1] - 2026-11-24
### 🔄 런처 0.3.1 — V2 화면 방향
- 런처 0.3.0은 패널마다 화면이 180도 뒤집혀 나왔다. V2 보드는 패널이 뒤집혀 붙어 있어(앱도 `U8G2_R2`가 정방향)
  esp-launcher V2 보드 정의에서 `rotate180`을 켰다. `firmware/Launcher/` 번들을 0.3.1로 바꿨다.
- 실기 확인 — 런처 화면 정방향, 메뉴·버튼 정상. 0.3.0을 설치한 보드는 런처 Info → Update로 0.3.1을 받는다.

## [v0.17.0] - 2026-11-24
### 🌐 웹 플래셔 · 🚀 런처(esp-launcher) 추가
- **웹 플래셔 1.10.0** (`web/`·`tools/collect-firmware.mjs`·`firmware/`·`.github/workflows/deploy-web.yml`): V1 1.9.0(V1 `3913776`)을 가져와
  주소(`https://worynim.github.io/DeskStream-V2/`)·제목·링크를 V2로, 수집 스크립트의 라이브러리를 `DeskStreamV2Core`로 바꿨다.
  목록은 V2 15개 앱(GPS_DASH 제외)과 런처. PC 클라이언트 다운로드는 V1 저장소 Release를 가리킨다.
- 펌웨어 15개를 `nologo_esp32c3_super_mini`(`partitions.csv`가 있는 앱은 `huge_app`)로 export 빌드해 수집했다.
  모든 앱이 런처 설치 슬롯 ota_0(1,572,864 B)에 들어간다 — 가장 큰 DS_DECK 1,424,592 B.
- **런처 0.3.0** (`firmware/Launcher/`): esp-launcher에 V2 보드 `deskstream_v2_c3`를 추가해 내보낸 번들 — SH1106 × 4(SCL 0 공유·SDA 2/1/10/7 SW I2C),
  버튼 3/5/21/9, 진입 BTN1(GPIO 3)을 누른 채 리셋 후 2초. 레이아웃은 V1과 같은 `ds4m-v1`, 카탈로그는 V2 Pages의 `firmware/manifest.launcher.json`.
- `DeskStreamV2Core` v0.9.0: `ds::returnToLauncher()` (V1 DeskStreamCore 0.7.0 반영, 라이브러리에만 추가).
- 검증: `collect-firmware.mjs --check` 통과, 웹 빌드·로컬 미리보기 확인, 라이브러리 호스트 테스트 통과, 런처 C3 두 보드 빌드·호스트 테스트 통과.
  **실기 확인은 아직** (런처 설치·SH1106 화면·버튼·BTN1 진입·앱 설치는 V2 보드에서 확인 필요).

## [v0.16.0] - 2026-11-20
### 📖 Page_Turner 이식 · V1 동기화 도구
- `Page_Turner` v1.2.0: V1 v1.1.0(V1 v4.44.0, `9c96d88`)을 DeskStreamV2Core로 이식. 코드 변경은 include·주석·버전 문자열과
  화면 끄기 전 `waitIdle()` 제거(V2 `push()`는 동기)뿐이다. 딥슬립 깨우기 버튼 BTN1·BTN2는 V2에서 GPIO 3·5로 0~5 범위 안이다.
- 호스트 테스트 통과, 컴파일 745,379 B(공통 `partitions.csv`). 실기 확인 — 세로 화면·BLE 페어링·넘기기·설정 저장·화면 끄기·딥슬립과 깨우기 정상.
- V1 동기화: `V1_SYNC.md`(기준 커밋·앱별 버전 대응표·반영 이력), `scripts/v1-sync.sh`(새 V1 커밋을 폴더별로 분류, 앱 단위 3-way 적용),
  Claude Code `/sync-v1` 스킬(`.claude/skills/sync-v1/`). 지난 동기화(v0.14.0·v0.15.0)를 다시 적용해 코드 결과가 같음을 확인했다.

## [v0.15.0] - 2026-11-19
### 💾 Universal_Timer 1.4.0 — V1 1.3.0 반영
- `Universal_Timer` v1.4.0: V1 v1.3.0(V1 v4.42.0)의 변경을 가져왔다 — 버튼으로 바꾼 시간을 START 시 NVS에 저장해 다시 켜도 유지, 일시정지 후 재개해도 TIME OVER 해제 시 처음 START한 시간으로 복원. 이력은 `Universal_Timer/RELEASE_NOTES.md`.
- 컴파일 확인(442,582 B). 실기 확인 — 재부팅 후 설정 시간 유지, 일시정지 후 알람 복원 정상.

## [v0.14.0] - 2026-11-18
### 📊 Agent_Monitor PC 데몬 0.8.0 — V1 변경 반영
- `Agent_Monitor` PC 데몬 v0.8.0: V1 v4.40.2 · v4.41.0(`c58516b`)의 PC 데몬 0.7.1 · 0.8.0을 그대로 가져왔다 — 상세 화면에서 닫은 세션이 다시 나타나던 문제 수정, `[usage] poll` 로 Claude 사용량 직접 조회(macOS, 기본 꺼짐). 펌웨어는 0.8.0 그대로(주석만 변경). 이력은 `Agent_Monitor/RELEASE_NOTES.md`.
- 파이썬 테스트 65개 통과. 실기 확인은 아직.

## [v0.13.0] - 2026-11-17
### 📡 Wireless_Analyzer 이식
- `Wireless_Analyzer` v0.6.0: V1 0.5.1을 DeskStreamV2Core로 이식. 코드 변경은 include·주석·버전 문자열뿐이다.
- 호스트 테스트 통과. 실기 확인 — WiFi 스캔·채널 활동량·BLE 스캔과 화면 전송이 함께 정상, 6개 화면·버튼 정상.

## [v0.12.0] - 2026-11-17
### 🎤 Sound_Visualizer_4_OLEDs 이식
- `Sound_Visualizer_4_OLEDs` v3.7.0: V1 v3.6.0을 DeskStreamV2Core로 이식. 마이크 입력을 GPIO 0(ADC1_CH0) → GPIO 4(ADC1_CH4)로 바꿨다.
- `DeskStreamV2Core` v0.8.0: 마이크 핀 상수 `ds::kMicPin`·`ds::kMicAdcChannel` 추가 (기존 API 변경 없음).
- 라이브러리 호스트 테스트 통과. 실기 확인 — GPIO 4 마이크 입력에 스펙트럼 반응, 화면·버튼 정상.

## [v0.11.0] - 2026-11-17
### ⌨️ DS_DECK 이식
- `DS_DECK` v1.7.0: V1 v1.6.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석뿐이다.
- 실기 확인 — BLE 키보드 페어링·매크로·아이콘·웹 설정 정상.

## [v0.10.0] - 2026-11-17
### 🤖 Agent_Monitor 이식
- `Agent_Monitor` 펌웨어 v0.8.0: V1 펌웨어 0.7.1을 DeskStreamV2Core로 이식. 코드 변경은 include·주석·버전 문자열뿐이다.
  PC 데몬(0.7.0)·`p0_spike/`는 그대로 복사했다.
- 호스트 테스트·파이썬 테스트 통과. 실기 확인 — PC 데몬 연결·키 등록·세션 표시·승인·버튼 정상.

## [v0.9.0] - 2026-11-17
### 🎬 Screen_To_OLEDs 이식
- `Screen_To_OLEDs` 펌웨어 v2.4.0: V1 펌웨어 v2.3.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석뿐이다. PC 스트리머(2.3.4)는 그대로 복사했다.
- `Screen_To_OLEDs`·`OLED_Wide_test`(v1.4.1): 플립 기본값을 OFF(정방향)로 바꿨다 — 저장값이 없는 보드가 뒤집혀 시작하지 않는다.
- 실기 확인 — 스트리밍(약 17~30fps)·방향·화면 순서·버튼 정상.

## [v0.8.0] - 2026-11-17
### 📊 Stats_Monitor 이식
- `Stats_Monitor` v1.7.0: V1 펌웨어 v1.6.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석뿐이다. PC 클라이언트(2.4.2)는 그대로 복사했다.
- 실기 확인 — PC 클라이언트와 BLE 연결, 지표 표시·버튼 정상 (BLE와 BitBang 전송을 함께 쓰는 첫 프로젝트).

## [v0.7.0] - 2026-11-17
### 🌤️ Smart_Info_Station 이식
- `Smart_Info_Station` v2.11.0: V1 v2.10.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석뿐이다.
- 실기 확인 — 데이터 수신·화면·반전 4종(패널 명령 직접 전송)·버튼 정상.

## [v0.6.0] - 2026-11-17
### 🌍 World_Clock 이식
- `World_Clock` v0.2.0: V1 v0.1.0을 DeskStreamV2Core로 이식. 코드 변경은 include와 버전 문자열뿐이다.
- 호스트 테스트 통과. 실기 확인 — 화면·도시 설정·버튼 정상 (V1의 0.1.0은 실제 보드 확인 전 배포본이었고, 이번이 첫 실기 확인이다).

## [v0.5.0] - 2026-11-17
### 🕐 Chinese_Clock 이식
- `Chinese_Clock` v1.2.0: V1 v1.1.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석, 테스트가 읽는 라이브러리 경로뿐이다.
- 호스트 테스트·JS 교차 검증 통과. 실기 확인 — 화면·버튼·웹 설정 정상.

## [v0.4.0] - 2026-11-17
### 🕐 ENG_Clock 이식
- `ENG_Clock` v1.2.0: V1 v1.1.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석, 테스트가 읽는 라이브러리 경로뿐이다.
- JS ↔ 펌웨어 교차 검증 통과. 실기 확인 — 화면·버튼·웹 설정 정상.

## [v0.3.0] - 2026-11-17
### 🕐 Hangeul_Clock 이식
- `Hangeul_Clock` v2.12.0: V1 v2.11.1을 DeskStreamV2Core로 이식. 코드 변경은 include와 주석, 테스트가 읽는 라이브러리 경로뿐이다.
  설정(NVS `clock`)·폰트가 이어진다.
- 호스트 테스트·웹 페이지 JS 검증 통과. 실기 확인 — 시간 표시·버튼·웹 설정 정상 (WiFi와 BitBang 전송을 함께 쓰는 첫 프로젝트).
- `Hangeul_Clock_bitbang_i2c`(v1.1.2)를 저장소에서 삭제했다 — `Hangeul_Clock` v2.12.0이 대체한다. 함께 들어 있던 Multi_BitBang(GPLv3) 소스도 없어졌다.
- `HARDWARE.md`: 출처 표기를 `ds_board.h`로 바꿨다.

## [v0.2.0] - 2026-11-17
### 🧩 Game_Of_Life · Universal_Timer 이식
- `Game_Of_Life` v1.2.0: V1 v1.1.1을 DeskStreamV2Core로 이식. 난수 시드를 `analogRead(0)` → `esp_random()`으로 바꿨다(GPIO 0 = OLED SCL).
- `Universal_Timer` v1.3.0: V1 v1.2.0을 DeskStreamV2Core로 이식. 코드 변경은 include뿐이다.
- 둘 다 실기 확인 — 4화면 표시·버튼 4개(GPS와 선을 공유하는 BTN3 포함)·부저 정상.

## [v0.1.0] - 2026-11-17
### 🧱 V1 저장소 구조 이관 + 첫 포팅 (OLED_Wide_test)
- `libraries/DeskStreamV2Core` v0.7.0: V1 `DeskStreamCore` v0.6.1의 보드 정의(`ds_board.h`)와 화면 전송 계층을
  4버스 동시 BitBang(SH1106 128x64 × 4)으로 바꾼 공통 라이브러리. 호스트 테스트 9종 통과.
- `scripts/link-arduino-lib.sh`: 스케치북에 `DeskStreamV2Core` 심볼릭 링크를 만든다.
- `OLED_Wide_test` v1.4.0: V1 v1.3.1을 DeskStreamV2Core로 이식. 실기 확인 — 4화면 정방향·순서 정상, 30fps.
- 실기에서 정한 것: 방향은 V1과 같다(`U8G2_R2` + `setFlip(false)`가 정방향). 화면 0~3 = 왼쪽부터 OLED1~4.
- `AI_GUIDE.md`: V2 보드·DeskStreamV2Core 기준 작업 가이드 (V1 프로젝트 이관 절차 포함).
- `README.md`: V2 저장소 소개·프로젝트 목록·빌드 방법.
