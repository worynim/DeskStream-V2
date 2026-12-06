[English](README.md) | **한국어**

# Air_Mouse — 에어 마우스

보드를 손에 쥐고 흔들어 PC 커서를 움직이는 BLE 마우스. MPU-6050 자이로로 손 회전을 읽는다.

- **좌우 = 수직축 회전(요), 위아래 = 앞뒤 끄덕임(피치)**. 중력 방향을 계속 추적하므로 손목을 비틀어 쥐어도 좌우가 늘 수평이다.
- **클릭 흔들림 막기**: 움직임을 50ms 모았다가 보낸다. 버튼이 눌리거나 떼지는 순간 아직 안 보낸 움직임을 버리고 150ms 커서를 멈춘다.
  누르기 직전 손가락 힘이 들어가며 생긴 흔들림과 누른 뒤 흔들림이 둘 다 커서에 안 들어간다.
- **흘러감 방지**: 켤 때 약 1초 가만히 두면 자이로를 맞춘다(`Hold still`). 느린 떨림(1°/s 아래)은 데드존으로 뺀다.
  책상에 내려놓으면(0.8초 가만히) 커서가 멈추고 자이로 바이어스를 다시 맞춘다.
- 화면 글자는 세로로 나온다(손에 쥐었을 때 화면 1 쪽이 위).
- 버튼을 1분 안 누르면 화면을 끈다(번인 방지). 버튼은 화면을 켜면서 그대로 동작한다. OLED 밝기는 대비 10.

## 조작 (화면을 눌러 버튼을 누른다)

| 화면 | 평소 | 설정 화면 |
|:--|:--|:--|
| 1 | 왼쪽 클릭 (누른 채 움직이면 드래그) | 값 − |
| 2 | 오른쪽 클릭 | 값 + |
| 3 | 커서를 화면 가운데로 | 다음 항목 |
| 4 | 설정 열기 | 저장하고 나가기 |

런처: BTN1을 누른 채 리셋/전원 연결.

### 설정 항목 (NVS `airmouse`)

| 항목 | 값 | 기본 |
|:--|:--|:--|
| SPEED | 1~10 (한 단계마다 1.25배) | 5 (1° = 12px) |
| ACCEL | OFF / LOW / MID / HIGH — 빠르게 휘두를수록 더 멀리 | MID |
| GRIP | 어느 쪽을 PC로 향하는가: `END 1` 화면 1 쪽 끝(리모컨처럼) / `END 4` 화면 4 쪽 끝 / `BACK` 화면이 나를 보고 뒷면이 PC | END 1 |
| CENTER | 가운데로 방식: `ABS` 절대 좌표 리포트 / `EDGE` 왼쪽 위 끝으로 민 뒤 960·540px 되돌리기 | ABS |

위아래가 반대로 움직이면 GRIP을 END 1 ↔ END 4로, 비틀 때 커서가 위아래로 움직이면 BACK을 고른다.
`EDGE`는 OS 마우스 가속 때문에 정확한 가운데가 아니며, 1920×1080을 가정한다. `ABS`는 여러 모니터면 전체 바탕화면의 가운데로 간다.

## 페어링

PC·폰 블루투스에서 **DS Air Mouse**를 연결한다 (Just Works, 본딩). 끊기면 다시 광고해 자동으로 다시 붙는다.

## 배선

[Tilt_Fluid](../Tilt_Fluid/README.ko.md)·[Tilt_Level](../Tilt_Level/README.ko.md)과 같은 배선이다. V2 보드는 빈 GPIO가 없어
MPU-6050(0x68, 호환 칩 WHO_AM_I 0x70)을 HW I2C 400kHz로 **NeoPixel 선 + GPS 포트 RX 선**에 붙인다.
MPU SDA → **GPIO 8**(NeoPixel 데이터 선), MPU SCL → **GPIO 20**(GPS 포트 GPS TX → ESP RX 선), VCC 3.3V, GND로 잇는다.
GPS 모듈은 뺀다. 핀은 `config.h`의 `kMpuSdaPin`/`kMpuSclPin`.

- GPIO 8은 스트래핑 핀(부팅 때 High여야 함)이다. MPU 모듈(GY-521)의 풀업이 High로 잡아 주므로 문제없다.
- NeoPixel이 SDA 선에 그대로 붙어 있으면 I2C 신호를 색 데이터로 받아 **엉뚱한 색으로 깜빡일 수 있다**. 이 앱은 NeoPixel을 쓰지 않는다.
- GPIO 21(BTN3)은 I2C와 무관해 화면 3(커서 가운데로)을 그대로 쓴다.

자이로 ±1000°/s, 가속도 ±4g, 저역 필터 42Hz, 200Hz로 읽고 BLE 리포트는 최대 100Hz.
5초마다 시리얼(115200, USB CDC)에 `[STAT]`(샘플 Hz, 연결, 쉼, 위쪽 방향, 바이어스, 요·피치, 보낸 이동, 버린 샘플, 원시값)을 찍는다.

> 실기 테스트 중 — 0.2.0에서 커서 위아래가 반대로 움직여 0.2.1에서 고쳤다(2026-12-06). BACK 쥐기와 나머지 기능은 아직 확인하지 않았다.

## 파일

| 파일 | 내용 |
|:--|:--|
| `Air_Mouse.ino` | 센서·버튼·BLE·그리기·설정 |
| `air_math.h/.cpp` | 중력 추적, 요·피치, 속도·가속·데드존, 쉼·바이어스, 지연 버퍼·클릭 멈춤, 모서리 가운데 (순수 C++) |
| `hid_mouse.h/.cpp` | NimBLE HID 마우스 (상대 리포트 1 + 절대 리포트 2) |
| `mpu6050.h/.cpp` | MPU-6050 읽기·자이로 보정 (HW I2C, SDA 8 / SCL 20) |
| `config.h` | 상수 |
| `test/` | 호스트 테스트 `bash test/run_all.sh` |

## 빌드

[웹 플래셔](https://worynim.github.io/DeskStream-V2/)(14번)에서 바로 굽거나, 기기의 런처 목록에서 설치한다. 직접 빌드하려면
DeskStreamV2Core(`bash scripts/link-arduino-lib.sh`)·U8g2가 필요하다.

```
arduino-cli compile --fqbn "esp32:esp32:nologo_esp32c3_super_mini:CDCOnBoot=cdc,CPUFreq=160,PartitionScheme=huge_app" Air_Mouse
```
NimBLE-Arduino 2.x가 필요하다 (Page_Turner와 같다). `partitions.csv`·`build_opt.h`는 Page_Turner와 같다.
