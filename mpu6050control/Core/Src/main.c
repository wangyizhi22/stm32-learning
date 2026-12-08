/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "motor.h"
#include "mpu6050.h"
#include "encoder.h"
#include "pid.h"
#include <math.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */



/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SAMPLE_PERIOD_MS 20U

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_TIM3_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
  HAL_StatusTypeDef mpu_status = mpu6050_init();
  if (HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1) != HAL_OK) {
    Error_Handler();
  }
  if (USART1_StartReceive() != HAL_OK) {
    Error_Handler();
  }
  encoder_init();
  uint32_t last_sample_ms = HAL_GetTick();
  uint32_t sample_slot_ms = last_sample_ms;
  uint32_t last_mpu_retry_ms = last_sample_ms;
  float gyro_z_raw = NAN;  // 首次成功读取前，I5 暂无有效样本
  static volatile int32_t position_counts;  // 编码器累计计数，方便调试时观察
  float gyro_z_bias = -100.0f;
  float gyro_z_omega = NAN;
  float yaw_deg = 0.0f;

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    uint32_t now = HAL_GetTick();
    uint32_t slot_elapsed_ms = now - sample_slot_ms;
    if (slot_elapsed_ms >= SAMPLE_PERIOD_MS)
    {
      // 对齐到最近一个 20 ms 节拍；错过的周期不补读。
      sample_slot_ms = now - slot_elapsed_ms % SAMPLE_PERIOD_MS;
      float dt_s = (now - last_sample_ms) * 0.001f;
      last_sample_ms = now;

      uint8_t consecutive_sample = isfinite(gyro_z_raw) && slot_elapsed_ms < 2U * SAMPLE_PERIOD_MS;
      gyro_z_raw = NAN;
      gyro_z_omega = NAN;
      if (mpu_status == HAL_OK)
      {
        MPU6050_Data mpu_data;
        mpu_status = mpu6050_read_data(&mpu_data);
        if (mpu_status == HAL_OK)
        {
          gyro_z_raw = mpu_data.Gyro_Z_RAW;
          // 首帧和断采后的首帧只更新角速度，不用本帧读数回填缺失角度。
          raw_calc(gyro_z_bias, gyro_z_raw, consecutive_sample ? dt_s : 0.0f, &gyro_z_omega, &yaw_deg);
        }
      }

      int16_t delta = encoder_delta();
      position_counts += delta;

      float period_ms;
      float measured_rpm = encoder_read_rpm(&period_ms);
      float rpm_ref = motor_control_update(measured_rpm, dt_s, (float)position_counts, isfinite(gyro_z_raw) ? yaw_deg : NAN);
      // VOFA+ JustFloat：I0～I4 电机数据，I5～I7 陀螺仪数据，I8 限坡后的目标转速
      struct 
      {
        float position;
        float increment;
        float target_rpm;
        float measured_rpm;
        float period_ms;
        float gyro_z_raw;
        float yaw_deg;
        float gyro_z_omega;
        float rpm_ref;
        uint8_t tail[4];
      } 
      sample = 
      {
        (float)position_counts, (float)delta, (float)V_des, measured_rpm, period_ms, gyro_z_raw, yaw_deg, gyro_z_omega, rpm_ref, {0x00, 0x00, 0x80, 0x7F}
      };
      HAL_UART_Transmit(&huart1, (uint8_t *)&sample, sizeof(sample), 10);
    }

    if (mpu_status != HAL_OK && now - last_mpu_retry_ms >= 100U)
    {
      last_mpu_retry_ms = now;
      HAL_I2C_DeInit(&hi2c1);
      __HAL_RCC_I2C1_FORCE_RESET();
      __HAL_RCC_I2C1_RELEASE_RESET();
      MX_I2C1_Init();
      mpu_status = mpu6050_init();
    }
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
