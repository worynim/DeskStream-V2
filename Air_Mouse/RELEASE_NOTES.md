# Release Notes - DeskStream Air Mouse

## [v0.2.0] - 2026-12-06
### 🔧 V2 이식 (V1 0.1.0 반영)
- DeskStreamV2Core로 이식. MPU-6050은 V2 Tilt_Fluid·Tilt_Level과 같은 배선: SDA GPIO 8(NeoPixel 선) / SCL GPIO 20(GPS 포트 RX 선),
  HW I2C 버스를 앱이 직접 만든다(`mpuBegin(sda, scl, …)`). 오류 때 `i2c_master_bus_reset`으로 버스를 푼다 (Tilt_Level 0.3.0 코드).
- 화면이 BitBang이라 V1의 `display.waitIdle()` 버스 공유 대기를 뺐다. 버튼·조작·BLE·움직임 계산은 V1과 같다 (BTN3 = 커서 가운데로).
- 호스트 테스트 통과. 실기 확인 대기.

## [v0.1.0] - 2026-12-06 (V1)
### ✨ 첫 버전
- MPU-6050 자이로로 손 회전 → BLE HID 마우스 커서. 중력 추적으로 비틀어 쥐어도 좌우가 수평.
- BTN1 왼쪽 클릭(드래그), BTN2 오른쪽 클릭, BTN3 커서 가운데(절대 좌표 / 모서리 방식), BTN4 설정(속도·가속·쥐는 방향·가운데 방식).
- 클릭 흔들림 막기: 50ms 지연 버퍼 + 버튼 누름·뗌 때 버퍼 버리고 150ms 멈춤.
- 켤 때 자이로 보정, 데드존, 내려놓으면 멈춤·바이어스 재보정. 1분 무입력 화면 끄기.
