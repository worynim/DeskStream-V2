// worynim@gmail.com
/**
 * @file mpu6050.cpp
 * @brief MPU-6050 가속도 읽기 구현 — 화면 버스 하나를 같이 쓰는 BitBang I2C (mpu6050.h 참조)
 * @details 핀은 Open-Drain: 출력 래치 1 = 놓음(풀업이 HIGH), 0 = LOW로 당김. 입력 버퍼가 살아 있어(INPUT_OUTPUT_OD)
 *          같은 핀으로 ACK·데이터를 읽는다. 반주기는 CPU 사이클 카운터로 기다린다.
 *          버튼 태스크가 끼어들어도 SCL LOW 구간이 길어질 뿐이라(I2C는 정적) 문제없다.
 */
#include "mpu6050.h"
#include <Arduino.h>
#include <driver/gpio.h>
#include <soc/gpio_struct.h>
#include "esp_cpu.h"

namespace tf {

namespace {
constexpr uint8_t kRegPwrMgmt1 = 0x6B;
constexpr uint8_t kRegConfig = 0x1A;
constexpr uint8_t kRegAccelConfig = 0x1C;
constexpr uint8_t kRegAccelXout = 0x3B;
constexpr uint8_t kRegWhoAmI = 0x75;
constexpr uint32_t kStretchTimeoutUs = 1000;   ///< SCL이 이보다 오래 LOW면(누가 붙잡음) 실패

uint8_t s_addr = 0x68;
uint32_t s_sclBit = 1u << 0;
uint32_t s_sdaBit = 1u << 7;
uint32_t s_halfCycles = 200;   ///< SCL 반주기 (CPU 사이클)

inline void waitHalf() {
    const uint32_t t0 = esp_cpu_get_cycle_count();
    while ((uint32_t)(esp_cpu_get_cycle_count() - t0) < s_halfCycles) {
    }
}
inline void sclLow() { GPIO.out_w1tc.val = s_sclBit; }
inline void sdaLow() { GPIO.out_w1tc.val = s_sdaBit; }
inline void sdaRelease() { GPIO.out_w1ts.val = s_sdaBit; }
inline bool sdaRead() { return GPIO.in.val & s_sdaBit; }

/** SCL을 놓고 실제로 HIGH가 될 때까지 (풀업 상승·클럭 스트레칭) 기다린다 */
inline bool sclHigh() {
    GPIO.out_w1ts.val = s_sclBit;
    for (int n = 0; n < 64; n++)
        if (GPIO.in.val & s_sclBit) return true;
    const uint32_t t0 = micros();
    while (!(GPIO.in.val & s_sclBit))
        if ((uint32_t)(micros() - t0) > kStretchTimeoutUs) return false;
    return true;
}

/** START (또는 반복 START): SCL HIGH 동안 SDA를 내린다 */
bool start() {
    sdaRelease();
    waitHalf();
    if (!sclHigh()) return false;
    waitHalf();
    if (!sdaRead()) return false;   // 누가 SDA를 붙잡고 있다
    sdaLow();
    waitHalf();
    sclLow();
    return true;
}

/** STOP: SCL HIGH 동안 SDA를 올린다. 끝나면 두 선 모두 놓인 상태 (화면 드라이버가 보는 유휴 상태) */
void stop() {
    sdaLow();
    waitHalf();
    sclHigh();
    waitHalf();
    sdaRelease();
    waitHalf();
}

/** 1바이트 쓰기 (MSB 먼저). ACK(SDA LOW)면 true */
bool writeByte(uint8_t b) {
    for (int i = 0; i < 8; i++) {
        if (b & 0x80) sdaRelease();
        else sdaLow();
        b <<= 1;
        waitHalf();
        if (!sclHigh()) return false;
        waitHalf();
        sclLow();
    }
    sdaRelease();
    waitHalf();
    if (!sclHigh()) return false;
    waitHalf();
    const bool ack = !sdaRead();
    sclLow();
    return ack;
}

/** 1바이트 읽기. ack = 더 읽을 것이 있으면 true (마지막 바이트는 NACK) */
bool readByte(uint8_t& out, bool ack) {
    sdaRelease();
    uint8_t v = 0;
    for (int i = 0; i < 8; i++) {
        waitHalf();
        if (!sclHigh()) return false;
        waitHalf();
        v = (uint8_t)((v << 1) | (sdaRead() ? 1 : 0));
        sclLow();
    }
    if (ack) sdaLow();
    waitHalf();
    if (!sclHigh()) return false;
    waitHalf();
    sclLow();
    sdaRelease();
    out = v;
    return true;
}

/** 실패 뒤 버스 풀기 — SDA를 놓고 SCL 9번, 그리고 STOP (MPU가 읽기 도중이면 SDA를 놓게 한다) */
void recover() {
    sdaRelease();
    for (int i = 0; i < 9; i++) {
        waitHalf();
        sclHigh();
        waitHalf();
        sclLow();
    }
    stop();
}

/** reg를 쓰고, rxLen > 0이면 반복 START 후 rxLen바이트를 읽는다 */
bool transfer(uint8_t reg, const uint8_t* tx, size_t txLen, uint8_t* rx, size_t rxLen) {
    bool ok = start() && writeByte((uint8_t)(s_addr << 1)) && writeByte(reg);
    for (size_t i = 0; ok && i < txLen; i++) ok = writeByte(tx[i]);
    if (ok && rxLen) {
        ok = start() && writeByte((uint8_t)((s_addr << 1) | 1));
        for (size_t i = 0; ok && i < rxLen; i++) ok = readByte(rx[i], i + 1 < rxLen);
    }
    if (ok) stop();
    else recover();
    return ok;
}

bool writeReg(uint8_t reg, uint8_t val) { return transfer(reg, &val, 1, nullptr, 0); }
}  // namespace

void mpuSetHz(uint32_t hz) {
    if (hz == 0) hz = 100000;
    const uint32_t cpuHz = getCpuFrequencyMhz() * 1000000UL;
    s_halfCycles = cpuHz / (2 * hz);
}

bool mpuBegin(uint8_t sclPin, uint8_t sdaPin, uint8_t addr, uint32_t hz, uint8_t* whoAmI) {
    s_addr = addr;
    s_sclBit = 1u << sclPin;
    s_sdaBit = 1u << sdaPin;
    mpuSetHz(hz);
    // 화면 핀이면 이미 같은 모드다. 래치를 먼저 1(놓음)로 두고 방향을 정해 선이 튀지 않게 한다.
    GPIO.out_w1ts.val = s_sclBit | s_sdaBit;
    gpio_set_direction((gpio_num_t)sclPin, GPIO_MODE_INPUT_OUTPUT_OD);
    gpio_set_direction((gpio_num_t)sdaPin, GPIO_MODE_INPUT_OUTPUT_OD);

    uint8_t id = 0;
    if (!transfer(kRegWhoAmI, nullptr, 0, &id, 1)) return false;
    if (whoAmI) *whoAmI = id;
    return writeReg(kRegPwrMgmt1, 0x01)       // 깨우기, 클럭 = 자이로 X PLL
        && writeReg(kRegConfig, 0x03)         // 저역 필터 44Hz
        && writeReg(kRegAccelConfig, 0x00);   // ±2g
}

bool mpuReadAccel(AccelRaw& out) {
    uint8_t b[6];
    if (!transfer(kRegAccelXout, nullptr, 0, b, 6)) return false;
    for (int i = 0; i < 3; i++) out.v[i] = (int16_t)((b[2 * i] << 8) | b[2 * i + 1]);
    return true;
}

}  // namespace tf
