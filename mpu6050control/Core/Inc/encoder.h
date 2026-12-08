#if !defined(ENCODER_H)
#define ENCODER_H

#include <stdint.h>


void encoder_init(void);
int16_t encoder_delta(void);
float encoder_read_rpm(float *period_ms);


#endif
