// worynim@gmail.com
/**
 * @file mpu6050.h
 * @brief MPU-6050 가속도 읽기 (SDA GPIO 8 / SCL GPIO 20, HW I2C)
 * @details V2 보드에는 빈 GPIO가 없어 SDA = GPIO 8(NeoPixel 데이터 선, 스트래핑), SCL = GPIO 20(GPS 포트
 *          GPS TX → ESP RX 선)을 쓴다. GPS 모듈은 빼고 NeoPixel은 쓰지 않는다. 화면은 BitBang이라 HW I2C 버스
 *          I2C_NUM_0은 이 앱이 혼자 만든다. 장치 핸들은 읽을 때마다 붙였다 뗀다 — 부팅 속도 시험에서 속도를 바꾸기 위해서다.
 */
#ifndef TILT_FLUID_MPU6050_H
#define TILT_FLUID_MPU6050_H

#include <stdint.h>

namespace tf {

struct AccelRaw {
    int16_t v[3];   ///< ax, ay, az (±2g, 16384 LSB/g)
};

/**
 * 버스를 만들고 깨운 뒤 ±2g·저역 필터 44Hz로 설정한다. 응답이 없으면 false. whoAmI에 0x75 값을 돌려준다.
 */
bool mpuBegin(uint8_t sdaPin, uint8_t sclPin, uint8_t addr, uint32_t hz, uint8_t* whoAmI);
/** 이후 읽기에 쓸 SCL 속도 */
void mpuSetHz(uint32_t hz);
/** 가속도 6바이트를 읽는다. 실패하면 false */
bool mpuReadAccel(AccelRaw& out);

}  // namespace tf

#endif
