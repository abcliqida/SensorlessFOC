//
// Created by unimage on 2026/8/19.
//

#include "filter.h"

float lpf(lpf_handle_t* h,float raw) {
    float filted = h->k*h->y_1delay + (1 - h->k)*raw;
    h->y_1delay = filted;
    return filted;
}