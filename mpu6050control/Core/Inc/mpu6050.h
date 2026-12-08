#ifndef MPU6050_H
#define MPU6050_H

#include "stm32f1xx_hal.h"

typedef struct
{
  float Accel_X_RAW;
  float Accel_Y_RAW;
  float Accel_Z_RAW;
  float Gyro_X_RAW;
  float Gyro_Y_RAW;
  float Gyro_Z_RAW;
} MPU6050_Data;

HAL_StatusTypeDef mpu6050_read_data(MPU6050_Data *data);
HAL_StatusTypeDef mpu6050_read_ID(uint8_t *ID);
HAL_StatusTypeDef mpu6050_init(void);
void raw_calc(float gyro_z_bias, float gyro_z_raw, float dt_s, float *gyro_z_omega, float *yaw_deg);

#endif


