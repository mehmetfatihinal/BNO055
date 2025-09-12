#include "bno055.h"
#include <string.h>

static uint8_t mem_read(BNO055_Handle_t *dev, uint8_t reg, uint8_t *buf, uint16_t len) {
    return (HAL_I2C_Mem_Read(dev->hi2c, dev->i2c_addr, reg, 1, buf, len, HAL_MAX_DELAY) == HAL_OK);
}
static uint8_t mem_write(BNO055_Handle_t *dev, uint8_t reg, const uint8_t *buf, uint16_t len) {
    return (HAL_I2C_Mem_Write(dev->hi2c, dev->i2c_addr, reg, 1, (uint8_t*)buf, len, HAL_MAX_DELAY) == HAL_OK);
}
static uint8_t write_u8(BNO055_Handle_t *dev, uint8_t reg, uint8_t val) {
    return mem_write(dev, reg, &val, 1);
}
static uint8_t read_u8(BNO055_Handle_t *dev, uint8_t reg, uint8_t *val) {
    return mem_read(dev, reg, val, 1);
}

uint8_t BNO055_SetOpMode(BNO055_Handle_t *dev, uint8_t mode) {
    if (!write_u8(dev, BNO055_OPR_MODE_ADDR, mode)) return 0;
    HAL_Delay(30);
    return 1;
}

uint8_t BNO055_SetUnits_Default(BNO055_Handle_t *dev) {
    // 0x00 => °C, m/s², °, °/s, Windows orientation
    return write_u8(dev, BNO055_UNIT_SEL_ADDR, 0x00);
}

uint8_t BNO055_Init(BNO055_Handle_t *dev) {
    uint8_t id = 0;

    // Kimlik doğrulama
    if (!read_u8(dev, BNO055_CHIP_ID_ADDR, &id)) return 0;
    if (id != BNO055_CHIP_ID_VAL) return 0;

    // CONFIG moduna al
    if (!BNO055_SetOpMode(dev, BNO055_OPMODE_CONFIG)) return 0;

    // Power mode normal
    if (!write_u8(dev, BNO055_PWR_MODE_ADDR, BNO055_PWRMODE_NORMAL)) return 0;
    HAL_Delay(10);

    // Birim seçimi (°C, m/s², °, °/s)
    if (!BNO055_SetUnits_Default(dev)) return 0;

    // Harici kristal kullan (opsiyonel)
    // SYS_TRIGGER bit7 = EXT_CLK, bit5 = RST_SYS
    // Önce reset atıp beklemek iyi olur
    if (!write_u8(dev, BNO055_SYS_TRIGGER_ADDR, 0x20)) return 0; // RST_SYS
    HAL_Delay(650);

    // Yeniden CONFIG modunda
    if (!BNO055_SetOpMode(dev, BNO055_OPMODE_CONFIG)) return 0;

    if (dev->use_ext_crystal) {
        if (!write_u8(dev, BNO055_SYS_TRIGGER_ADDR, 0x80)) return 0; // EXTCLK enable
        HAL_Delay(10);
    } else {
        if (!write_u8(dev, BNO055_SYS_TRIGGER_ADDR, 0x00)) return 0; // internal osc
        HAL_Delay(10);
    }

    // Son olarak NDOF fusion mod
    if (!BNO055_SetOpMode(dev, BNO055_OPMODE_NDOF)) return 0;
    HAL_Delay(30);

    return 1;
}

uint8_t BNO055_ReadEuler(BNO055_Handle_t *dev, float *heading, float *roll, float *pitch) {
    uint8_t buf[6];
    if (!mem_read(dev, BNO055_EULER_H_LSB, buf, 6)) return 0;
    int16_t h = (int16_t)((buf[1] << 8) | buf[0]);
    int16_t r = (int16_t)((buf[3] << 8) | buf[2]);
    int16_t p = (int16_t)((buf[5] << 8) | buf[4]);
    if (heading) *heading = (float)h / BNO055_EULER_SCALE;
    if (roll)    *roll    = (float)r / BNO055_EULER_SCALE;
    if (pitch)   *pitch   = (float)p / BNO055_EULER_SCALE;
    return 1;
}

uint8_t BNO055_ReadQuaternion(BNO055_Handle_t *dev, float *w, float *x, float *y, float *z) {
    uint8_t buf[8];
    if (!mem_read(dev, BNO055_QUAT_W_LSB, buf, 8)) return 0;
    int16_t W = (int16_t)((buf[1] << 8) | buf[0]);
    int16_t X = (int16_t)((buf[3] << 8) | buf[2]);
    int16_t Y = (int16_t)((buf[5] << 8) | buf[4]);
    int16_t Z = (int16_t)((buf[7] << 8) | buf[6]);
    if (w) *w = (float)W / BNO055_QUAT_SCALE;
    if (x) *x = (float)X / BNO055_QUAT_SCALE;
    if (y) *y = (float)Y / BNO055_QUAT_SCALE;
    if (z) *z = (float)Z / BNO055_QUAT_SCALE;
    return 1;
}

uint8_t BNO055_ReadLinearAccel(BNO055_Handle_t *dev, float *ax, float *ay, float *az) {
    uint8_t buf[6];
    if (!mem_read(dev, BNO055_LIA_X_LSB, buf, 6)) return 0;
    int16_t x = (int16_t)((buf[1] << 8) | buf[0]);
    int16_t y = (int16_t)((buf[3] << 8) | buf[2]);
    int16_t z = (int16_t)((buf[5] << 8) | buf[4]);
    if (ax) *ax = (float)x / BNO055_ACC_SCALE;
    if (ay) *ay = (float)y / BNO055_ACC_SCALE;
    if (az) *az = (float)z / BNO055_ACC_SCALE;
    return 1;
}

uint8_t BNO055_ReadGravity(BNO055_Handle_t *dev, float *gx, float *gy, float *gz) {
    uint8_t buf[6];
    if (!mem_read(dev, BNO055_GRV_X_LSB, buf, 6)) return 0;
    int16_t x = (int16_t)((buf[1] << 8) | buf[0]);
    int16_t y = (int16_t)((buf[3] << 8) | buf[2]);
    int16_t z = (int16_t)((buf[5] << 8) | buf[4]);
    if (gx) *gx = (float)x / BNO055_ACC_SCALE;
    if (gy) *gy = (float)y / BNO055_ACC_SCALE;
    if (gz) *gz = (float)z / BNO055_ACC_SCALE;
    return 1;
}

uint8_t BNO055_GetCalibStatus(BNO055_Handle_t *dev, uint8_t *sys, uint8_t *gyro, uint8_t *acc, uint8_t *mag) {
    uint8_t v=0;
    if (!read_u8(dev, BNO055_CALIB_STAT_ADDR, &v)) return 0;
    if (sys)  *sys  = (v >> 6) & 0x03;
    if (gyro) *gyro = (v >> 4) & 0x03;
    if (acc)  *acc  = (v >> 2) & 0x03;
    if (mag)  *mag  = (v >> 0) & 0x03;
    return 1;
}

uint8_t BNO055_WaitFullyCalibrated(BNO055_Handle_t *dev, uint32_t timeout_ms) {
    uint32_t start = HAL_GetTick();
    while ((HAL_GetTick() - start) < timeout_ms) {
        uint8_t s,g,a,m;
        if (!BNO055_GetCalibStatus(dev, &s, &g, &a, &m)) return 0;
        if (s==3 && g==3 && a==3 && m==3) return 1;
        HAL_Delay(100);
    }
    return 0; // timeout
}

// 22 bayt kalibrasyon profilini oku
uint8_t BNO055_ReadCalibProfile(BNO055_Handle_t *dev, BNO055_CalibProfile_t *prof) {
    // Config modunda olmalıyız
    if (!BNO055_SetOpMode(dev, BNO055_OPMODE_CONFIG)) return 0;
    uint8_t raw[22];
    if (!mem_read(dev, BNO055_ACC_OFFSET_LSB, raw, 22)) return 0;
    // Sıra: ACC_OFF X/Y/Z, MAG_OFF X/Y/Z, GYR_OFF X/Y/Z, ACC_RADIUS, MAG_RADIUS
    int16_t *p = (int16_t*)raw;
    prof->acc_offset_x = p[0];
    prof->acc_offset_y = p[1];
    prof->acc_offset_z = p[2];
    prof->mag_offset_x = p[3];
    prof->mag_offset_y = p[4];
    prof->mag_offset_z = p[5];
    prof->gyr_offset_x = p[6];
    prof->gyr_offset_y = p[7];
    prof->gyr_offset_z = p[8];
    prof->acc_radius   = p[9];
    prof->mag_radius   = p[10];
    return 1;
}

uint8_t BNO055_WriteCalibProfile(BNO055_Handle_t *dev, const BNO055_CalibProfile_t *prof) {
    if (!BNO055_SetOpMode(dev, BNO055_OPMODE_CONFIG)) return 0;
    uint8_t raw[22];
    int16_t *p = (int16_t*)raw;
    p[0]=prof->acc_offset_x; p[1]=prof->acc_offset_y; p[2]=prof->acc_offset_z;
    p[3]=prof->mag_offset_x; p[4]=prof->mag_offset_y; p[5]=prof->mag_offset_z;
    p[6]=prof->gyr_offset_x; p[7]=prof->gyr_offset_y; p[8]=prof->gyr_offset_z;
    p[9]=prof->acc_radius;   p[10]=prof->mag_radius;
    if (!mem_write(dev, BNO055_ACC_OFFSET_LSB, raw, 22)) return 0;
    // Fusion moda geri
    if (!BNO055_SetOpMode(dev, BNO055_OPMODE_NDOF)) return 0;
    HAL_Delay(30);
    return 1;
}
