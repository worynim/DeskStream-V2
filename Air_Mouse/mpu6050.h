// worynim@gmail.com
/**
 * @file mpu6050.h
 * @brief MPU-6050 가속도·자이로 읽기 (SDA GPIO 8 / SCL GPIO 20, HW I2C — V2 Tilt_Level과 같은 방식)
 * @details V2 보드에는 빈 GPIO가 없어 SDA = GPIO 8(NeoPixel 데이터 선, 스트래핑), SCL = GPIO 20(GPS 포트
 *          GPS TX → ESP RX 선)을 쓴다. GPS 모듈은 빼고 NeoPixel은 쓰지 않는다. 화면은 BitBang이라 HW I2C 버스
 *          I2C_NUM_0은 이 앱이 혼자 만든다. 장치 핸들은 읽을 때마다 붙였다 뗀다.
 *          설정: 자이로 ±1000°/s, 가속도 ±4g, 저역 필터 42Hz.
 */
#ifndef AIR_MOUSE_MPU6050_H
#define AIR_MOUSE_MPU6050_H

#include <stdint.h>

namespace am {

struct ImuRaw {
    int16_t accel[3];   ///< ax, ay, az (±4g, 8192 LSB/g)
    int16_t gyro[3];    ///< gx, gy, gz (±1000°/s, 32.8 LSB/(°/s))
};

/** 버스 만들기·리셋·깨우기·범위 설정. 응답이 없으면 false. whoAmI에 0x75 값 (호환 칩은 0x70) */
bool mpuBegin(uint8_t sdaPin, uint8_t sclPin, uint8_t addr, uint32_t hz, uint8_t* whoAmI);
/** 가속도+자이로 14바이트를 한 번에 읽는다 */
bool mpuRead(ImuRaw& out);

struct GyroCal {
    int16_t offset[3];   ///< 자이로 오프셋 레지스터에 쓴 값
    int16_t range;       ///< 고른 시도의 축별 최대-최소 중 가장 큰 값 (LSB)
    uint8_t tries;
    bool still;          ///< 가만히 있는 동안 쟀는가
};
/** 자이로 바이어스를 재서 오프셋 레지스터에 쓴다 (가만히 약 1초씩, 흔들리면 다시). 블로킹 */
GyroCal mpuCalibrateGyro();

}  // namespace am

#endif
