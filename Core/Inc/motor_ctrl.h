//
// Created by unimage on 2026/9/12.
//

#ifndef SENSORLESSFOC_MOTOR_CTRL_H
#define SENSORLESSFOC_MOTOR_CTRL_H

#include "tim.h"

typedef struct{
    float A;
    float B;
    float C;
}Var3s_t;

typedef struct{
    float alpha;
    float beta;
}Var2s_t;

typedef struct{
    float d;
    float q;
}Var2r_t;

typedef enum {
    pos_mode = 4,
    spd_mode = 3,
    curr_mode = 2,
    volt_mode = 1,
    asc_mode = 0,
}ctrl_mode_e;

typedef struct {
    uint16_t angle_raw;
    Var2r_t curr_2r_cmd;
    Var2r_t curr_2r_cmd_ext;
    Var2r_t volt_2r_cmd;
    Var2s_t volt_2s_cmd;
    Var3s_t curr_3s_fbk;
    Var2s_t curr_2s_fbk;
    Var2r_t curr_2r_fbk;
    Var2s_t volt_2s_cmd_ext;
    Var3s_t volt_3s_cmd;
    float pos_cmd;
    float pos_fbk;
    float spd_cmd;
    float spd_cmd_ext;
    float spd_fbk;
    float spd_fbk_filted;
    float kp_pos;
    float kp_spd;
    float ki_spd;
    float Rs;
    float Ld;
    float Lq;
    float angle_elec;
    float angle_mech;
    float spd_err_intg;
    float kp_id;
    float kp_iq;
    float ki_id;
    float ki_iq;
    float id_err_intg;
    float iq_err_intg;
    float psi_f;
    float wc_curr;
    ctrl_mode_e ctrl_mode;
    TIM_HandleTypeDef* htim;
}motor_ctrl_handler_t;

extern motor_ctrl_handler_t pitch_chanel;
extern motor_ctrl_handler_t roll_chanel;

void motor_ctrl(motor_ctrl_handler_t* h);
void motor_ctrl_init(void);
void luenberger(void);

#endif //SENSORLESSFOC_MOTOR_CTRL_H
