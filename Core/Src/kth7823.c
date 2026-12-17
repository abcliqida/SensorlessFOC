//
// Created by unimage on 2026/9/12.
//

#include "kth7823.h"
#include "stdint.h"
#include "gpio.h"
#include "spi.h"
#include "math.h"
#include "motor_ctrl.h"
#include "filter.h"

uint8_t spi1_tx[3] = {0x00,0x00,0x00};
uint8_t spi1_rx[3] = {};
uint16_t angle_raw = 0;

lpf_handle_t spd_lpf_handle = {.k = 0.996868246041639f,.y_1delay = 0.f};


void kth7823_read_data(void) {
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET);           //dv
    HAL_SPI_TransmitReceive_IT(&hspi1,spi1_tx,spi1_rx,3);             //dv
}

void kth7823_data_process(void) {
    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET);
    angle_raw = spi1_rx[0] << 8 | spi1_rx[1];
    pitch_chanel.angle_elec = ((float)(((angle_raw + 0xffff - 13670)%0xffff)%9362))/9362.f*2*M_PI;

    // if (4094 <= angle_raw  && angle_raw < 12652) {
    //     pitch_chanel.angle_elec = (angle_raw - 4094.f)/(12652.f - 4094.f)*2.f*M_PI;
    // }else if (12652 <= angle_raw  && angle_raw < 21972) {
    //     pitch_chanel.angle_elec = (angle_raw - 12652.f)/(21972.f - 12652.f)*2.f*M_PI;
    // }else if (21972 <= angle_raw  && angle_raw < 31966) {
    //     pitch_chanel.angle_elec = (angle_raw - 21972.f)/(31966.f - 21972.f)*2.f*M_PI;
    // }else if (31966 <= angle_raw  && angle_raw < 40972) {
    //     pitch_chanel.angle_elec = (angle_raw - 31966.f)/(40972.f - 31966.f)*2.f*M_PI;
    // }else if (40972 <= angle_raw  && angle_raw < 50020) {
    //     pitch_chanel.angle_elec = (angle_raw - 40972.f)/(50020.f - 40972.f)*2.f*M_PI;
    // }else if (50020 <= angle_raw  && angle_raw < 60155) {
    //     pitch_chanel.angle_elec = (angle_raw - 50020.f)/(60155.f - 50020.f)*2.f*M_PI;
    // }else if (60155 <= angle_raw) {
    //     pitch_chanel.angle_elec = (angle_raw - 60155.f)/(4094.f + 65536.f - 60155.f)*2.f*M_PI;
    // }else if (angle_raw < 4094) {
    //     pitch_chanel.angle_elec = (angle_raw + 65536.f - 60155.f)/(4094.f + 65536.f - 60155.f)*2.f*M_PI;
    // }

    pitch_chanel.angle_mech = ((float)angle_raw)/65536.f*2*M_PI;

    pitch_chanel.pos_fbk = pitch_chanel.angle_mech;

    static uint32_t cnt = 0;
    cnt = (cnt + 1)%1;
    if (cnt == 0) {
        static float angle_mech_prev = 0;
        float delta_angle_mech = pitch_chanel.angle_mech - angle_mech_prev;
        if (delta_angle_mech > 0.8*2*M_PI) {
            delta_angle_mech = delta_angle_mech - 2*M_PI;
        }
        else if(delta_angle_mech < -0.8*2*M_PI) {
            delta_angle_mech = delta_angle_mech + 2*M_PI;
        }
        pitch_chanel.spd_fbk = (delta_angle_mech/0.0001f)*7;
        pitch_chanel.spd_fbk_filted = lpf(&spd_lpf_handle,pitch_chanel.spd_fbk);

        angle_mech_prev = pitch_chanel.angle_mech;
    }
}