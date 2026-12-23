#include "encoder.h"


void encoder_init(Encoder *e, TIM_HandleTypeDef *htim){
    e->htim = htim;
    HAL_TIM_Encoder_Start(htim, TIM_CHANNEL_ALL);
    int32_t count = (int32_t)__HAL_TIM_GET_COUNTER(htim);
    for(int i = 0; i < ENC_WIN; i++){
        e->hist[i] = count;   // get the first few count values
    }
    e->speed = 0.0f;
    e->idx = 0;
    e->angle = 0.0f;
}


void encoder_update(Encoder *e){
    int32_t new_count = (int32_t)__HAL_TIM_GET_COUNTER(e->htim);
    int32_t old_count = e->hist[e->idx];
    e->hist[e->idx] = new_count;
    e->idx = (e->idx + 1) % ENC_WIN;

    e->speed = (float) (new_count - old_count) * (1000.0f/ENC_WIN);

    int32_t r = new_count % TOTAL_ENC_CNT;
    if (r < 0) r += TOTAL_ENC_CNT;
    e->angle = (float)r * 360.0f / (float)TOTAL_ENC_CNT;
}

int32_t encoder_counts(Encoder *e){
    return (int32_t)__HAL_TIM_GET_COUNTER(e->htim);
}

float encoder_speed(Encoder *e){
    return e->speed;
}

float encoder_angle(Encoder *e){
    return e->angle;
}