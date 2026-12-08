#include "pid.h"

void PID_Reset(PID_TypeDef *pid)
{
    pid->previous_error = 0.0f;
    pid->integral_output = 0.0f;
    pid->has_previous = false;
}

float PID_Compute(PID_TypeDef *pid, float SP, float FB, float dt_s, float max_duty)
{
    if (dt_s <= 0.0f) 
    {
        return 0.0f;
    }

    float error = SP - FB;
    float previous = pid->has_previous ? pid->previous_error : error;

    float p = pid->Kp * error;
    float d = (pid->Kd == 0.0f) ? 0.0f : pid->Kd * (error - previous) / dt_s;

    float i_step = pid->Ki * (error + previous) * 0.5f * dt_s;
    float candidate = p + pid->integral_output + i_step + d;

    bool pushes_past_limit = (candidate > max_duty && i_step > 0.0f) || (candidate < 0.0f && i_step < 0.0f);
    if (!pushes_past_limit) 
    {
        pid->integral_output += i_step;
    }

    pid->previous_error = error;
    pid->has_previous = true;

    float duty = p + pid->integral_output + d;
    if (duty > max_duty) 
    {
        return max_duty;
    }
    if (duty < 0.0f) 
    {
        return 0.0f;
    }
    return duty;
}