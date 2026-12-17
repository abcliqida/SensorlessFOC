//
// Created by unimage on 2026/10/31.
//

#include "../Inc/adc_sample.h"

#include "adc.h"

#include "motor_ctrl.h"

#include "filter.h"

static lpf_handle_t ia_lpf_handle = {.k = 0.1f,.y_1delay = 0.f};
static lpf_handle_t ib_lpf_handle = {.k = 0.1f,.y_1delay = 0.f};
static lpf_handle_t ic_lpf_handle = {.k = 0.1f,.y_1delay = 0.f};

uint32_t adc_raw[3] = {0};
float vdc = 0;
float vout = 0;

void adc_data_process(void) {
    adc_raw[0] = HAL_ADC_GetValue(&hadc2);
    adc_raw[1] = HAL_ADC_GetValue(&hadc2);
    adc_raw[2] = HAL_ADC_GetValue(&hadc2);
    vout = ((float)adc_raw[1])/4096.f*3.3f;
    float ia = (vout - 1.5985f)/(10.f*0.005f) - (-0.94f);
    pitch_chanel.curr_3s_fbk.A = lpf(&ia_lpf_handle,ia);
    vout = ((float)adc_raw[2])/4096.f*3.3f;
    float ic = (vout - 1.5985f)/(10.f*0.005f) - (-0.94f);
    pitch_chanel.curr_3s_fbk.C = lpf(&ic_lpf_handle,ic);
    pitch_chanel.curr_3s_fbk.B = - pitch_chanel.curr_3s_fbk.A - pitch_chanel.curr_3s_fbk.C;
}