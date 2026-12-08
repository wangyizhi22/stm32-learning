#ifndef PID_H
#define PID_H

#include <stdbool.h>

typedef struct 
{
    float Kp, Ki, Kd;
    float previous_error;
    float integral_output;
    bool has_previous;
} PID_TypeDef;

void PID_Reset(PID_TypeDef *pid);
float PID_Compute(PID_TypeDef *pid, float SP, float FB, float dt_s, float max_duty);

#endif