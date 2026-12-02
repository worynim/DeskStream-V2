// worynim@gmail.com
/**
 * @file mpu6050.h
 * @brief MPU-6050 가속도 읽기 (GPS 포트 GPIO 20/21에 HW I2C)
 * @details V2 보드에는 빈 GPIO가 없어 GPS 포트를 MPU에 쓴다: SDA = GPIO 20(GPS TX → ESP RX 선),
 *          SCL = GPIO 21(ESP TX → GPS RX 선, BTN3와 공유). 화면은 BitBang이라 HW I2C 버스 I2C_NUM_0은
 *          이 앱이 혼자 만든다. 장치 핸들은 읽을 때마다 붙였다 뗀다 — 부팅 속도 시험에서 속도를 바꾸기 위해서다.
 *          BTN3는 SCL에 1kΩ으로 붙어 있어, 읽는 도중 누르면 SCL이 LOW로 잡혀 그 읽기만 실패한다 (타임아웃).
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
 * @note buttons.begin() 뒤에 부른다 (BTN3 핀 설정을 I2C가 덮어쓴다).
 */
bool mpuBegin(uint8_t sdaPin, uint8_t sclPin, uint8_t addr, uint32_t hz, uint8_t* whoAmI);
/** 이후 읽기에 쓸 SCL 속도 */
void mpuSetHz(uint32_t hz);
/** 가속도 6바이트를 읽는다. 실패하면 false */
bool mpuReadAccel(AccelRaw& out);

}  // namespace tf

#endif
