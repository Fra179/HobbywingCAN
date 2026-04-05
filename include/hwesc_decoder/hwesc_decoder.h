#pragma once

#include <stdint.h>

typedef struct {
    float rpm;
    float pwm_duty;
    float voltage;
    float current;
    uint8_t mos_temp;
    uint8_t throttle_input;
    uint8_t last_counter;
} HWESC_State_t;

uint8_t decode_temperature(uint8_t temp_raw);

void parse_hw_esc_can(uint32_t id, uint8_t dlc, const uint8_t *data, HWESC_State_t *esc);
