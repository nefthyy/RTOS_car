#ifndef ENCODER_H
#define ENCODER_H

#include <stdint.h>
#include "stm32f4xx_hal.h"

#define ENC_WIN            10
#define TOTAL_ENC_CNT      

typedef struct{
    TIM_HandleTypeDef *htim;
    int32_t hist[ENC_WIN];
    uint32_t idx;
    float speed;
    float angle;
} Encoder;

void encoder_init(Encoder *e, TIM_HandleTypeDef *htim);
void encoder_update(Encoder *e);
int32_t encoder_counts(Encoder *e);
float encoder_speed(Encoder *e);
float encoder_angle(Encoder *e);