#if !defined(MOTOR_H)
#define MOTOR_H

#include <stdint.h>

enum {
  MOTOR_MODE_UNSELECTED = 0x00U,
  MOTOR_MODE_SPEED = 0x02U,
  MOTOR_MODE_POSITION = 0x03U,
  MOTOR_MODE_ATTITUDE = 0x04U
};


#define MOTOR_ENABLE_FRAME_HEADER   0x07U
#define MOTOR_ID                    0x0CU
#define MOTOR_MODE_FRAME_TAIL       (MOTOR_ID + 1U)
#define MOTOR_SPEED_FRAME_HEADER    (MOTOR_ID + 0x02U)
#define MOTOR_POSITION_FRAME_HEADER (MOTOR_ID + 0x03U)
#define MOTOR_ENABLE_FRAME_SIZE     5U
#define MOTOR_MODE_FRAME_SIZE       4U
#define MOTOR_SPEED_FRAME_SIZE      5U
#define MOTOR_POSITION_FRAME_SIZE   7U
#define MOTOR_RX_BYTE_TIMEOUT_MS    20U

extern volatile int16_t V_des;
extern volatile int16_t P_des;
extern volatile float position_count;
void process_motor_frame(const uint8_t *frame, uint8_t length);
void motor_gogo(void);
void motor_degogo(void);
/* 返回速度模式或位置模式的斜坡参考转速，供 VOFA+ I8 显示。 */
float motor_control_update(float measured_rpm, float dt_s, float measured_position, float yaw_deg);

#endif
