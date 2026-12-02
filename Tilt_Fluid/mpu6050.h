// worynim@gmail.com
/**
 * @file mpu6050.h
 * @brief MPU-6050 가속도 읽기 (화면 BitBang 버스 하나를 같이 쓴다)
 * @details V2 보드에는 HW I2C 버스도 빈 GPIO도 없다. 그래서 MPU-6050(0x68)을 OLED 버스 하나에
 *          병렬로 붙인다 — SCL은 공유 GPIO 0, SDA는 그 화면의 SDA. 화면은 0x3C라 주소가 겹치지 않는다.
 *          다른 세 화면은 SCL이 움직여도 자기 SDA가 HIGH로 남아 START를 보지 못하므로 아무 일도 없다.
 *
 *          화면 엔진(DisplayCore)의 BitBang 드라이버는 화면 전용(쓰기만, 4버스 동시)이라
 *          읽기가 필요한 MPU는 여기서 같은 핀을 따로 비트뱅한다. V2의 push()는 전송을 끝내고 돌아오므로
 *          (waitIdle()은 빈 함수) loop()에서 push() 사이에 부르면 버스가 겹치지 않는다.
 *          끝나면 SCL·SDA를 항상 놓아(HIGH) 화면 드라이버가 유휴 버스를 보게 한다.
 */
#ifndef TILT_FLUID_MPU6050_H
#define TILT_FLUID_MPU6050_H

#include <stdint.h>

namespace tf {

struct AccelRaw {
    int16_t v[3];   ///< ax, ay, az (±2g, 16384 LSB/g)
};

/**
 * 핀을 정하고 깨운 뒤 ±2g·저역 필터 44Hz로 설정한다. 응답이 없으면 false. whoAmI에 0x75 값을 돌려준다.
 * @note 화면 핀이면 display.begin()이 이미 Open-Drain(입출력)으로 둔 뒤에 부른다.
 */
bool mpuBegin(uint8_t sclPin, uint8_t sdaPin, uint8_t addr, uint32_t hz, uint8_t* whoAmI);
/** 이후 읽기에 쓸 SCL 속도 (화면 전송 속도와 상관없다) */
void mpuSetHz(uint32_t hz);
/** 가속도 6바이트를 읽는다. 실패하면 false */
bool mpuReadAccel(AccelRaw& out);

}  // namespace tf

#endif
