//
// Created by unimage on 2026/9/12.
//

#include "user_callback.h"
#include "spi.h"
#include "kth7823.h"
#include "motor_ctrl.h"
#include "adc.h"
#include "adc_sample.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        if((htim->Instance->CR1 & TIM_CR1_DIR) == 0) {
            static uint32_t cnt = 0;
            cnt = (cnt + 1)%2;
            if (cnt == 0) {
                // as5048a_read_pitch();
                kth7823_read_data();
            }
            HAL_ADC_Start_IT(&hadc2);
            motor_ctrl(&pitch_chanel);
            luenberger();
        }
    }
}

void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        // as5048a_data_process_pitch();
        kth7823_data_process();
    }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc) {
    if (hadc->Instance == ADC2) {
        adc_data_process();
    }
}