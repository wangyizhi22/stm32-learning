#include "mpu6050.h"
#include "main.h"
#include "stm32f1xx_hal_i2c.h"
#include "stm32f1xx_hal.h"
#include "i2c.h"
#include "usart.h"
#include <math.h>

#define MPU6050_ADDR        (0x68U << 1)
#define MPU6050_WHO_AM_I    0x75U
#define MPU_ACCEL_XOUT_H    0x3BU
#define MPU6050_PWR_MGMT_1  0x6BU
#define MPU_DATA_TIMEOUT_MS 5U

HAL_StatusTypeDef mpu6050_read_data(MPU6050_Data *data)
{
    uint8_t buffer[14];
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, MPU_ACCEL_XOUT_H, I2C_MEMADD_SIZE_8BIT, buffer, sizeof(buffer), MPU_DATA_TIMEOUT_MS);
    if (status != HAL_OK) {
        return status;
    }

    data->Accel_X_RAW = (int16_t)(buffer[0] << 8 | buffer[1]);
    data->Accel_Y_RAW = (int16_t)(buffer[2] << 8 | buffer[3]);
    data->Accel_Z_RAW = (int16_t)(buffer[4] << 8 | buffer[5]);
    data->Gyro_X_RAW = (int16_t)(buffer[8] << 8 | buffer[9]);
    data->Gyro_Y_RAW = (int16_t)(buffer[10] << 8 | buffer[11]);
    data->Gyro_Z_RAW = (int16_t)(buffer[12] << 8 | buffer[13]);

    return HAL_OK;
}

HAL_StatusTypeDef mpu6050_read_ID(uint8_t *ID)
{
    return HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, MPU6050_WHO_AM_I, 1, ID, 1, 100);
}
HAL_StatusTypeDef mpu6050_init(void)
{
    HAL_StatusTypeDef status;
    uint8_t id = 0;

    status = mpu6050_read_ID(&id);
    if (status != HAL_OK)
    {
        return status;
    }
    
    if (id != 0x68U && id != 0x70U)
    {
        return HAL_ERROR;
    }

    uint8_t pwr_mgmt_1 = 0x00;             // 要写入的字节
    return HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, MPU6050_PWR_MGMT_1, 1, &pwr_mgmt_1, 1, 100);
}

void raw_calc(float gyro_z_bias, float gyro_z_raw, float dt_s, float *gyro_z_omega, float *yaw_deg)
{
    *gyro_z_omega = (gyro_z_raw - gyro_z_bias) / 131.0f;
    if (fabsf(*gyro_z_omega) < 0.2f)
{
    *gyro_z_omega = 0.0f;// 低于阈值的陀螺仪输出视为零，避免噪声累积,加死区
}
    *yaw_deg += *gyro_z_omega * dt_s;
}
