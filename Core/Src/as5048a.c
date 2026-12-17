//
// Created by unimage on 2026/11/3.
//

#include "../Inc/as5048a.h"
#include "gpio.h"
#include "spi.h"
#include "motor_ctrl.h"
#include "math.h"

static uint16_t pitch_rx = 0;

void as5048a_read_pitch(void) {
    uint16_t Tx = 0xFFFF;
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive_IT(&hspi1, (uint8_t*)&(Tx), (uint8_t*)&pitch_rx, 1);
}

void as5048a_data_process_pitch(void) {
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET);
    pitch_chanel.angle_raw = pitch_rx & 0x3FFF;
    pitch_chanel.angle_elec = ((float)((pitch_chanel.angle_raw + 16384 - 8039)%2340))/2340.f*2*M_PI;
}