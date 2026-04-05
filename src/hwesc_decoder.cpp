#include "hwesc_decoder/hwesc_decoder.h"

namespace {

static const struct {
    uint8_t adc_temp;
    uint8_t temp_C;
} kTempTable[] = {
    { 241,   0}, { 240,   1}, { 239,   2}, { 238,   3}, { 237,   4}, { 236,   5}, { 235,   6}, { 234,   7}, { 233,   8}, { 232,   9},
    { 231,  10}, { 230,  11}, { 229,  12}, { 228,  13}, { 227,  14}, { 226,  15}, { 224,  16}, { 223,  17}, { 222,  18}, { 220,  19},
    { 219,  20}, { 217,  21}, { 216,  22}, { 214,  23}, { 213,  24}, { 211,  25}, { 209,  26}, { 208,  27}, { 206,  28}, { 204,  29},
    { 202,  30}, { 201,  31}, { 199,  32}, { 197,  33}, { 195,  34}, { 193,  35}, { 191,  36}, { 189,  37}, { 187,  38}, { 185,  39},
    { 183,  40}, { 181,  41}, { 179,  42}, { 177,  43}, { 174,  44}, { 172,  45}, { 170,  46}, { 168,  47}, { 166,  48}, { 164,  49},
    { 161,  50}, { 159,  51}, { 157,  52}, { 154,  53}, { 152,  54}, { 150,  55}, { 148,  56}, { 146,  57}, { 143,  58}, { 141,  59},
    { 139,  60}, { 136,  61}, { 134,  62}, { 132,  63}, { 130,  64}, { 128,  65}, { 125,  66}, { 123,  67}, { 121,  68}, { 119,  69},
    { 117,  70}, { 115,  71}, { 113,  72}, { 111,  73}, { 109,  74}, { 106,  75}, { 105,  76}, { 103,  77}, { 101,  78}, {  99,  79},
    {  97,  80}, {  95,  81}, {  93,  82}, {  91,  83}, {  90,  84}, {  88,  85}, {  85,  86}, {  84,  87}, {  82,  88}, {  81,  89},
    {  79,  90}, {  77,  91}, {  76,  92}, {  74,  93}, {  73,  94}, {  72,  95}, {  69,  96}, {  68,  97}, {  66,  98}, {  65,  99},
    {  64, 100}, {  62, 101}, {  62, 102}, {  61, 103}, {  59, 104}, {  58, 105}, {  56, 106}, {  54, 107}, {  54, 108}, {  53, 109},
    {  51, 110}, {  51, 111}, {  50, 112}, {  48, 113}, {  48, 114}, {  46, 115}, {  46, 116}, {  44, 117}, {  43, 118}, {  43, 119},
    {  41, 120}, {  41, 121}, {  39, 122}, {  39, 123}, {  39, 124}, {  37, 125}, {  37, 126}, {  35, 127}, {  35, 128}, {  33, 129}
};

} // namespace

uint8_t decode_temperature(uint8_t temp_raw) {
    const int table_size = sizeof(kTempTable) / sizeof(kTempTable[0]);
    for (int i = 0; i < table_size; i++) {
        if (kTempTable[i].adc_temp <= temp_raw) {
            return kTempTable[i].temp_C;
        }
    }
    return 130;
}

void parse_hw_esc_can(uint32_t id, uint8_t dlc, const uint8_t *data, HWESC_State_t *esc) {
    const uint8_t msg_type = (id >> 8) & 0xFF;

    switch (msg_type) {
        case 0x52: {
            if (dlc < 4) {
                break;
            }

            const uint16_t raw_rpm = (data[1] << 8) | data[0];
            const uint16_t raw_pwm = (data[3] << 8) | data[2];
            esc->last_counter = (dlc >= 7) ? data[6] : 0;

            esc->rpm = (float)raw_rpm * 5.0f / 7.0f;
            esc->pwm_duty = (float)raw_pwm * 0.01f;
            break;
        }

        case 0x53: {
            if (dlc < 5) {
                break;
            }

            const uint8_t raw_mos_adc = data[0];
            const uint16_t raw_cur = (data[3] << 8) | data[2];

            esc->mos_temp = decode_temperature(raw_mos_adc);
            esc->current = (float)raw_cur * 0.1f;
            esc->throttle_input = data[4];
            esc->last_counter = (dlc >= 6) ? data[5] : 0;
            break;
        }

        case 0x54: {
            if (dlc < 2) {
                break;
            }

            const uint16_t raw_volt = (data[1] << 8) | data[0];
            esc->last_counter = (dlc >= 8) ? data[7] : 0;

            esc->voltage = (float)raw_volt * 0.008f;
            break;
        }

        default:
            break;
    }
}
