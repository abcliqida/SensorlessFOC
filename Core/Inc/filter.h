//
// Created by unimage on 2026/8/19.
//

#ifndef FLIGHTCTRL_FILTER_H
#define FLIGHTCTRL_FILTER_H

#include "stdint.h"

typedef struct {
    float k;
    float y_1delay;
}lpf_handle_t;

float lpf(lpf_handle_t* h,float raw);

#endif //FLIGHTCTRL_FILTER_H
