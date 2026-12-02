[English](README.md) | **한국어**

# Tilt_Fluid — 기울기 알갱이 유체

DeskStream의 화면 4개를 긴 수조 하나로 쓰고, MPU-6050으로 보드 기울기를 읽어 알갱이 약 1000개를 흘려보낸다.

- 수조 584x64 = 화면 4개(128x64) + 화면 사이 틈 3개(24px, 약 4mm). 틈은 보이지 않는 칸이라 알갱이가 지나가는 동안 실제 거리만큼 사라진다.
- 화면 평면 위의 중력 성분만 쓴다. 보드를 세우면 아래로 가라앉고, 좌우로 기울이면 그쪽으로 흐른다. 눕히면 기울인 만큼만 움직인다.
- 모드 3가지: **WATER**(FLIP 압력 계산으로 한 덩어리로 출렁임) · **SAND**(경사진 더미로 쌓임) · **HONEY**(느리고 끈적함).
- 정수(Q8 고정소수) 연산만 쓴다 — ESP32-C3에는 FPU가 없다. 40fps 목표, 프레임마다 물리 4단계(물은 2단계).
- 물은 FLIP/PIC 방식(Matthias Müller의 Ten Minute Physics): 알갱이 속도를 4px 격자로 모아 압력을 풀고 다시 돌려준다.
- OLED 밝기는 대비 10으로 낮게 둔다 (번인 감소).

## 조작 (화면을 눌러 버튼을 누른다)

| 화면 | 동작 |
|:--|:--|
| 1 | 모드 순환 WATER → SAND → HONEY |
| 2 | 알갱이 수 순환 500 → 1000 → 2000 → 3000 |
| 3 | 흔들기 (모든 알갱이에 무작위 속도) |
| 4 | 다시 뿌리기 (수조 전체에 흩뿌림) |
| 4 길게 | 기울기 보정 — 지금 자세를 수평(0)으로 저장 (`LEVEL SET`) |

모드·알갱이 수·기울기 보정값은 NVS `tiltfluid`에 저장된다. 평평한 곳에 두었는데 한쪽으로 쏠리면 화면 4를 길게 눌러 보정한다.

## 배선

V2 보드는 HW I2C 버스도 빈 GPIO도 없어 MPU-6050(주소 0x68)을 **화면 4(OLED4)와 병렬로** 붙인다:
MPU SCL → GPIO 0(화면 공유 SCL), MPU SDA → GPIO 7(OLED4 SDA), VCC 3.3V, GND.
화면은 0x3C라 주소가 겹치지 않고, 나머지 세 화면은 자기 SDA가 HIGH로 남아 START를 보지 못한다.
화면 엔진(DeskStreamV2Core)은 쓰기 전용이라 `mpu6050.cpp`가 같은 핀을 직접 400kHz(`kMpuI2cHz`)로 비트뱅해
프레임 사이에 읽는다 — V2 `push()`는 전송을 끝내고 돌아온다. 다른 화면 버스를 쓰려면 `config.h`의 `kMpuBus`를 바꾼다.

부팅 때 MPU를 400k/800k/1M/1.1MHz로 200번씩 읽어 실패 수를 시리얼(115200)로 보고하고,
실행 중에는 5초마다 fps·물리/그리기 시간·센서 원시값·읽기 실패 수를 출력한다.
센서 축과 수조 방향이 맞지 않으면 `config.h`의 `kWorldXAxis/Sign`, `kWorldYAxis/Sign`을 고친다.

## 파일

| 파일 | 내용 |
|:--|:--|
| `Tilt_Fluid.ino` | 센서·입력·그리기·저장 |
| `fluid.h/.cpp` | 시뮬레이션 (순수 C++, Arduino 의존 없음) |
| `flip.h/.cpp` | 물 모드 압력 격자 (FLIP) |
| `mpu6050.h/.cpp` | MPU-6050 가속도 읽기 (화면 버스에서 비트뱅) |
| `config.h` | 수조 크기·알갱이 수·모드별 물리·센서 상수 |
| `test/` | 호스트 테스트 (`bash test/run_all.sh`) |

## 빌드

- 라이브러리: DeskStreamV2Core(`bash scripts/link-arduino-lib.sh`), U8g2
- 보드: `esp32:esp32:nologo_esp32c3_super_mini`, CPU 160MHz, 기본 파티션

```bash
arduino-cli compile --fqbn "esp32:esp32:nologo_esp32c3_super_mini:CDCOnBoot=default,CPUFreq=160,PartitionScheme=default" Tilt_Fluid
```

```bash
bash Tilt_Fluid/test/run_all.sh
```
