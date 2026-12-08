#include "motor.h"
#include "stm32f1xx_hal.h"
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "pid.h"
#include <math.h>


volatile uint8_t motor_mode = MOTOR_MODE_UNSELECTED;
volatile uint8_t motor_enable = 0;  // 电机使能标志，0表示关闭，1表示开启
volatile int16_t V_des = 0;
volatile int16_t P_des = 0;
volatile float err_p = 0.0f;  // 位置环误差，单位为编码器计数


static PID_TypeDef speed_pid = 
{
    .Kp = 0.005f,
    .Ki = 0.05f,
    .Kd = 0.0f,
};

static volatile uint8_t speed_pid_reset_pending = 0U;



/* 位置环比例项：把位置误差换算成期望速度(rpm)。独立系数，不属于 PID_TypeDef。 */
static const float kp_p = 0.120f;


static uint8_t is_motor_mode(uint8_t mode)
{
  return mode >= MOTOR_MODE_SPEED && mode <= MOTOR_MODE_ATTITUDE;
}

static uint8_t sum_check(const uint8_t *frame, uint8_t check, uint8_t length)
{
  uint16_t sum = 0;
  for (uint8_t i = 0; i < length; ++i) {
    sum += frame[i];
  }
  return (uint8_t)sum == check;
}

static int16_t decode_int16_le(const uint8_t *data)
{
  uint16_t raw = (uint16_t)data[0] | ((uint16_t)data[1] << 8);
  return (int16_t)raw;
}

void process_motor_frame(const uint8_t *frame, uint8_t length)
{
  uint8_t checksum_index = length - 2U;
  if (!sum_check(frame, frame[checksum_index], checksum_index)) {
    return;
  }

  if (frame[0] == MOTOR_ID) {
    if (is_motor_mode(frame[1]) && frame[3] == MOTOR_MODE_FRAME_TAIL && motor_mode != frame[1]) 
    {
      V_des = 0;
      P_des = 0;
      motor_mode = frame[1];
      speed_pid_reset_pending = 1U;
      motor_degogo();
    }
  } else if (frame[0] == MOTOR_ENABLE_FRAME_HEADER && frame[1] == MOTOR_ID) {
    if (frame[2] == 0x14U && frame[4] == 0x15U) {
      motor_enable = 1;
      
    } else if (frame[2] == 0x16U && frame[4] == 0x17U) {
      motor_enable = 0;
      speed_pid_reset_pending = 1U;
      motor_degogo();
    }
  } else if (frame[0] == MOTOR_SPEED_FRAME_HEADER && motor_mode == MOTOR_MODE_SPEED &&
             frame[4] == MOTOR_SPEED_FRAME_HEADER) {
    V_des = decode_int16_le(&frame[1]);
    
  } else if (frame[0] == MOTOR_POSITION_FRAME_HEADER && motor_mode == MOTOR_MODE_POSITION &&
             frame[6] == MOTOR_POSITION_FRAME_HEADER) {
    P_des = decode_int16_le(&frame[1]);
    V_des = decode_int16_le(&frame[3]);
  }
}



void motor_gogo(void)
{
    int32_t target_rpm = V_des;
    uint32_t rpm = (uint32_t)(target_rpm < 0 ? -target_rpm : target_rpm);

    if (rpm > 235U) 
    {
    rpm = 235U;
    }

    // 加上 235 / 2 的整数部分
    uint32_t ccr = (rpm * 3600U + 117U) / 235U;

    // 在这里根据 target_rpm 的正负设置 AIN1、AIN2，再输出 PWM
    if (target_rpm >= 0) {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);   // AIN1 高电平
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET); // AIN2 低电平
    } else {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET); // AIN1 低电平
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);   // AIN2 高电平
    }
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_SET); // STBY 高电平，启用电机驱动
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, ccr);
}


void motor_degogo(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, GPIO_PIN_RESET); // STBY 低电平，禁用电机驱动
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
}



float motor_control_update(float measured_rpm, float dt_s, float measured_position, float yaw_deg)
{
    static int8_t previous_direction;

    uint32_t irq_state = __get_PRIMASK();
    __disable_irq();
    int16_t target = V_des;
    int16_t position = P_des;
    uint8_t enabled = motor_enable;
    uint8_t mode = motor_mode;
    uint8_t reset_pending = speed_pid_reset_pending;
    speed_pid_reset_pending = 0U;
    __set_PRIMASK(irq_state);

    // 姿态跟随：只对相邻角度的变化取最短路径，保留连续转动的圈数。
    static float yaw_start;
    static float continuous_yaw_deg;
    static float position_start;
    static uint8_t attitude_reference_valid = 0U;

    float target_position = (float)position;

    if (mode != MOTOR_MODE_ATTITUDE)
    {
        attitude_reference_valid = 0U;
    }
    else if (isfinite(yaw_deg))
    {
        if (!attitude_reference_valid)
        {
            yaw_start = yaw_deg;
            continuous_yaw_deg = yaw_start;
            position_start = measured_position;
            attitude_reference_valid = 1U;
        }
        else
        {
            float step_deg = yaw_deg - continuous_yaw_deg;
            if (fabsf(step_deg) > 180.0f)
            {
                step_deg = fmodf(step_deg, 360.0f);
                if (step_deg > 180.0f)
                {
                    step_deg -= 360.0f;
                }
                else if (step_deg < -180.0f)
                {
                    step_deg += 360.0f;
                }
            }
            continuous_yaw_deg += step_deg;
        }

        target_position = position_start + (continuous_yaw_deg - yaw_start) * 898.0f / 360.0f;
    }
    // 位置模式先算目标转速，V_des 只提供速度上限。
    float wanted_rpm = (float)target;

    uint8_t attitude_ready = (mode == MOTOR_MODE_ATTITUDE && attitude_reference_valid && isfinite(yaw_deg));

    uint8_t use_position_loop = (mode == MOTOR_MODE_POSITION || attitude_ready);
    


    if (use_position_loop)
    {
        err_p = target_position - measured_position;

        wanted_rpm = kp_p * err_p;

        if (fabsf(err_p) <= 3.0f)
        {
            wanted_rpm = 0.0f;
        }
        else if (mode == MOTOR_MODE_POSITION)
        {
            float limit_rpm = fabsf((float)target);
            wanted_rpm = fminf(fmaxf(wanted_rpm, -limit_rpm), limit_rpm);
        }
    }
    else
    {
        err_p = 0.0f;
    }
    
    static float rpm_ref = 0.0f;
    const float ramp_rate = 300.0f;
    uint8_t use_ramp = (mode == MOTOR_MODE_SPEED || mode == MOTOR_MODE_POSITION);

    if (reset_pending)
    {
        rpm_ref = 0.0f;
    }

    if (!use_ramp || !enabled || dt_s <= 0.0f || dt_s > 0.060f)
    {
        rpm_ref = 0.0f;
    }
    else if (mode == MOTOR_MODE_POSITION && wanted_rpm == 0.0f)
    {
        // 到位或限速为零时，清除上一次的速度参考。
        rpm_ref = 0.0f;
    }
    else
    {
        float goal_rpm = fminf(fmaxf(wanted_rpm, -235.0f), 235.0f);
        float max_step = ramp_rate * dt_s;
        float delta_rpm = goal_rpm - rpm_ref;
        rpm_ref += fminf(fmaxf(delta_rpm, -max_step), max_step);

        if (mode == MOTOR_MODE_POSITION)
        {
            // 新指令调低限速时，本拍的参考转速也要满足新限速。
            float limit_rpm = fabsf((float)target);
            rpm_ref = fminf(fmaxf(rpm_ref, -limit_rpm), limit_rpm);
        }
        wanted_rpm = rpm_ref;
    }

    int8_t direction = (wanted_rpm < 0.0f) ? -1 : 1;
    float speed_in_command_direction = direction * measured_rpm;
    if (!enabled || (mode != MOTOR_MODE_SPEED && !use_position_loop) || wanted_rpm == 0.0f || dt_s <= 0.0f || dt_s > 0.060f || speed_in_command_direction < -5.0f)
    {
        PID_Reset(&speed_pid);
        motor_degogo();
        return rpm_ref;
    }

    if (reset_pending || direction != previous_direction)
    {
        PID_Reset(&speed_pid);
    }

    // 两种模式共用这一份速度 PI。命令仍有效时才提交本轮积分和 PWM。
    float target_magnitude = fminf(fabsf(wanted_rpm), 235.0f);
    PID_TypeDef next_pid = speed_pid;
    float duty = PID_Compute(&next_pid, target_magnitude, speed_in_command_direction, dt_s, 0.50f);
    uint32_t ccr = (uint32_t)(duty * 3600.0f + 0.5f);

    irq_state = __get_PRIMASK();
    __disable_irq();
    if (motor_enable && motor_mode == mode && V_des == target && (mode != MOTOR_MODE_POSITION || P_des == position) && !speed_pid_reset_pending)
    {
        speed_pid = next_pid;
        previous_direction = direction;
        if (ccr == 0U)
        {
            motor_degogo();
        }
        else
        {
            HAL_GPIO_WritePin(GPIOB, AIN1_Pin, direction > 0 ? GPIO_PIN_SET : GPIO_PIN_RESET);
            HAL_GPIO_WritePin(GPIOB, AIN2_Pin, direction > 0 ? GPIO_PIN_RESET : GPIO_PIN_SET);
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, ccr);
            HAL_GPIO_WritePin(GPIOB, STBY_Pin, GPIO_PIN_SET);
        }
    }
    __set_PRIMASK(irq_state);
    return rpm_ref;
}
