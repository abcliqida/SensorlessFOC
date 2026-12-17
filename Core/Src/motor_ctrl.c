//
// Created by unimage on 2026/9/10.
//

#include "motor_ctrl.h"
#include "math.h"
#include "filter.h"
#include "string.h"
#include "usart.h"

#define SQRT_3                        1.732051f
#define TS_100US                      0.0001f
#define TS_50US                      0.00005f
#define TS_CTRL                       TS_50US

float vdc_fbk = 12;

uint8_t uart5_rx_buf[2][500] = {};
uint8_t uart5_tx_buf[2][500] = {};

enum {
    IF_mode = 0,
    snsrless_mode = 1,
}mode_flag;

float spd_high_th = 1000;
float spd_low_th = 100;

float IF_angle_elec = 0;
float IF_d_omega_elec = 2000;
float IF_omega_elec = 0;
float IF_omega_elec_max = 2000;

lpf_handle_t omega_obsv_lpf_handle = {.k = 0.996868246041639f,.y_1delay = 0.f};

motor_ctrl_handler_t pitch_chanel = {};
motor_ctrl_handler_t roll_chanel = {};

float omega_obsv = 0;
float omega_obsv_filted = 0;
float theta_e_obsv = 0;
float theta_e_err = 0;

float x[4] = {0};

void trans_2rto2s(Var2r_t* pVar2r,Var2s_t* pVar2s,float angle_elec)         //dv
{
    float cos_theta = cosf(angle_elec);                                             //dv
    float sin_theta = sinf(angle_elec);                                             //dv
    pVar2s->alpha = cos_theta*(pVar2r->d) - sin_theta*(pVar2r->q);                                           //dv
    pVar2s->beta = sin_theta*(pVar2r->d) + cos_theta*(pVar2r->q);                                            //dv
}

void trans_2sto3s(Var2s_t* pVar2s,Var3s_t* pVar3s)                //dv
{
    pVar3s->A = pVar2s->alpha;                                                                       //dv
    pVar3s->B = -0.5f*(pVar2s->alpha) + 0.5f*SQRT_3*(pVar2s->beta);                                          //dv
    pVar3s->C = -0.5f*(pVar2s->alpha) - 0.5f*SQRT_3*(pVar2s->beta);                                          //dv
}

void trans_3sto2s(Var3s_t* pVar3s,Var2s_t* pVar2s)                //dv
{
    pVar2s->alpha = 2.f/3.f*(pVar3s->A - 0.5*pVar3s->B - 0.5*pVar3s->C);
    pVar2s->beta = 2.f/3.f*(sqrtf(3)/2*pVar3s->B - sqrtf(3)/2*pVar3s->C);
}

void trans_2sto2r(Var2s_t* pVar2s,Var2r_t* pVar2r,float angle_elec)         //dv
{
    float cos_theta = cosf(angle_elec);                                             //dv
    float sin_theta = sinf(angle_elec);                                             //dv
    pVar2r->d =   cos_theta*(pVar2s->alpha) + sin_theta*(pVar2s->beta);                                           //dv
    pVar2r->q =  -sin_theta*(pVar2s->alpha) + cos_theta*(pVar2s->beta);                                            //dv
}

void svpwm2(TIM_HandleTypeDef* htim,Var2s_t* pVolt2s,Var3s_t* pVolt3s)                                      //dv
{
  Var2s_t Volt2s_Scaled;
  Volt2s_Scaled.alpha = pVolt2s->alpha/(vdc_fbk/SQRT_3);                             //dv
  Volt2s_Scaled.beta = pVolt2s->beta/(vdc_fbk/SQRT_3);                             //dv
  trans_2sto3s(&Volt2s_Scaled,pVolt3s);     //dv
  float mid = 0.0f;                                                        //dv
  if(pVolt3s->A > pVolt3s->B)                                               //dv
  {
    if(pVolt3s->B > pVolt3s->C)                                             //dv
    {
      mid = pVolt3s->B;                                                 //dv
    }
    else if(pVolt3s->A > pVolt3s->C)                                        //dv
    {
      mid = pVolt3s->C;                                                 //dv
    }
    else                                                            //dv
    {
      mid = pVolt3s->A;                                                 //dv
    }
  }
  else                                                              //dv
  {
    if (pVolt3s->A > pVolt3s->C)                                            //dv
    {
      mid = pVolt3s->A;                                                 //dv
    }
    else if(pVolt3s->B > pVolt3s->C)                                        //dv
    {
      mid = pVolt3s->C;                                                 //dv
    }
    else                                                            //dv
    {
      mid = pVolt3s->B;                                                 //dv
    }
  }
  float DutyA = (pVolt3s->A+mid*0.5f)*0.57735f+0.5f;                        //dv
  float DutyB = (pVolt3s->B+mid*0.5f)*0.57735f+0.5f;                        //dv
  float DutyC = (pVolt3s->C+mid*0.5f)*0.57735f+0.5f;                        //dv
  DutyA = DutyA>1 ? 1 : (DutyA<0 ? 0: DutyA);                       //dv
  DutyB = DutyB>1 ? 1 : (DutyB<0 ? 0: DutyB);                       //dv
  DutyC = DutyC>1 ? 1 : (DutyC<0 ? 0: DutyC);                       //dv


  uint32_t CompareA = ((uint32_t)((1-DutyA)*4250.0f))%4250;
  uint32_t CompareB = ((uint32_t)((1-DutyB)*4250.0f))%4250;
  uint32_t CompareC = ((uint32_t)((1-DutyC)*4250.0f))%4250;

  if(CompareA == 0)                                                          //dv
    CompareA = 1;                                                          //dv
  if(CompareB == 0)                                                          //dv
    CompareB = 1;                                                          //dv
  if(CompareC == 0)                                                         //dv
    CompareC = 1;                                                          //dv

  if(htim->Instance == TIM1)                                          //dv timer1 采用Chanel1、2、3
  {
    __HAL_TIM_SetCompare(htim,TIM_CHANNEL_1,CompareA);                //dv
    __HAL_TIM_SetCompare(htim,TIM_CHANNEL_2,CompareB);                //dv
    __HAL_TIM_SetCompare(htim,TIM_CHANNEL_3,CompareC);                //dv
  }
  if(htim->Instance == TIM8)                                          //dv timer8 采用chanel2、3、4
  {
    __HAL_TIM_SetCompare(htim,TIM_CHANNEL_2,CompareA);                //dv
    __HAL_TIM_SetCompare(htim,TIM_CHANNEL_3,CompareB);                //dv
    __HAL_TIM_SetCompare(htim,TIM_CHANNEL_4,CompareC);                //dv
  }
}

void asc(TIM_HandleTypeDef* htim)
{
    if(htim->Instance == TIM1)
    {
        __HAL_TIM_SetCompare(htim,TIM_CHANNEL_1,1);                //dv
        __HAL_TIM_SetCompare(htim,TIM_CHANNEL_2,1);                //dv
        __HAL_TIM_SetCompare(htim,TIM_CHANNEL_3,1);                //dv
    }
    if(htim->Instance == TIM8)
    {
        __HAL_TIM_SetCompare(htim,TIM_CHANNEL_2,1);                //dv
        __HAL_TIM_SetCompare(htim,TIM_CHANNEL_3,1);                //dv
        __HAL_TIM_SetCompare(htim,TIM_CHANNEL_4,1);                //dv
    }
}

void motor_ctrl(motor_ctrl_handler_t* h) {                              //dv

    static uint8_t mode_flag_prev = 0;

    float tmp_spd = IF_omega_elec;

    if (tmp_spd > 500)
        mode_flag = snsrless_mode;
    else if (tmp_spd < spd_low_th)
        mode_flag = IF_mode;
    else
        mode_flag = mode_flag_prev;
    mode_flag_prev = mode_flag;


    IF_omega_elec = IF_omega_elec + IF_d_omega_elec*TS_CTRL;
    if (IF_omega_elec >= IF_omega_elec_max)
        IF_omega_elec = IF_omega_elec_max;
    IF_angle_elec = IF_angle_elec + IF_omega_elec*TS_CTRL;
    IF_angle_elec = fmodf(IF_angle_elec,2*M_PI);


    switch (h->ctrl_mode) {                                             //dv
        case pos_mode:                                                  //dv
                h->spd_cmd = h->kp_pos*(h->pos_cmd - h->pos_fbk);       //dv
        case spd_mode:                                                  //dv
            if (h->ctrl_mode == spd_mode) {                             //dv
                h->spd_cmd = h->spd_cmd_ext;                            //？？？ 需要修改为外部指令
            }                                                           //dv
            // h->curr_2r_cmd.d = 0;                                       //dv
            // float omega_c = 200;                                                             //dv
            // float beta1 = 2*omega_c;                                                         //dv
            // float beta2 = omega_c*omega_c;                                                   //dv
            // float A_obsv[2][2] = {0};                                                        //dv
            // A_obsv[0][0] = -beta1;
            // A_obsv[0][1] = 1;
            // A_obsv[1][0] = -beta2;
            // A_obsv[1][1] = 0;
            //
            // float spd_fbk = pitch_chanel.spd_fbk_filted;
            // float spd_err = pitch_chanel.spd_cmd-spd_fbk;
            // static float z_prev[2] = {0};                                                     //dv
            // static float iq_cmd_prev = 0;                                                           //dv
            // float b = 10000.9392f;                                                               //dv
            // float z[2] = {0};
            // z[0] = z_prev[0] + TS_50US*(A_obsv[0][0]*z_prev[0] + A_obsv[0][1]*z_prev[1] + b*iq_cmd_prev + beta1*spd_fbk);
            // z[1] = z_prev[1] + TS_50US*(A_obsv[1][0]*z_prev[0] + A_obsv[1][1]*z_prev[1] + beta2*spd_fbk);
            // float kp = 12000;                                                                          //dv
            // float iq_cmd = (kp*spd_err - z[1])/b;                                        //dv
            // z_prev[0] = z[0];
            // z_prev[1] = z[1];
            // if ( fabs(iq_cmd) >= 42.2f ) {
            //     if (iq_cmd > 0) {
            //         iq_cmd = 42.2f;
            //     }else {
            //         iq_cmd = -42.2f;
            //     }
            // }
            // h->curr_2r_cmd.q = iq_cmd;     //dv
            // iq_cmd_prev = iq_cmd;

            float spd_err = 0;
            if (mode_flag == IF_mode) {
            }else if (mode_flag == snsrless_mode) {
                spd_err = h->spd_cmd - omega_obsv_filted;
                h->spd_err_intg = h->spd_err_intg + spd_err*TS_CTRL;
                h->curr_2r_cmd.q = h->kp_spd*spd_err + h->ki_spd*h->spd_err_intg;
            }
        case curr_mode:                                                 //dv
            if (h->ctrl_mode == curr_mode) {                            //dv
                h->curr_2r_cmd.d = h->curr_2r_cmd_ext.d;                                   //？？？ 需改为外部指令
                h->curr_2r_cmd.q = h->curr_2r_cmd_ext.q;                                   //？？？ 需改为外部指令
            }                                                           //dv
            trans_3sto2s(&h->curr_3s_fbk,&h->curr_2s_fbk);
            if (mode_flag == IF_mode) {
                trans_2sto2r(&h->curr_2s_fbk,&h->curr_2r_fbk,IF_angle_elec);
            }
            else if (mode_flag == snsrless_mode) {
                trans_2sto2r(&h->curr_2s_fbk,&h->curr_2r_fbk,theta_e_obsv);
            }

            if (mode_flag == IF_mode) {
                h->curr_2r_cmd.d =  6;
                h->curr_2r_cmd.q =  0;
            }else if (mode_flag == snsrless_mode) {
                h->curr_2r_cmd.d = 0;
            }


            // h->volt_2r_cmd.d = h->Rs*h->curr_2r_cmd.d;                          //dv
            // h->volt_2r_cmd.q = h->Rs*h->curr_2r_cmd.q;                          //dv
            float id_err = h->curr_2r_cmd.d - h->curr_2r_fbk.d;
            float iq_err = h->curr_2r_cmd.q - h->curr_2r_fbk.q;
            h->id_err_intg = h->id_err_intg + id_err*0.00005f;
            h->iq_err_intg = h->iq_err_intg + iq_err*0.00005f;
            h->volt_2r_cmd.d = h->kp_id*id_err + h->ki_id*h->id_err_intg;                          //dv
            h->volt_2r_cmd.q = h->kp_iq*iq_err + h->ki_iq*h->iq_err_intg;                          //dv
            h->volt_2r_cmd.q = fmaxf(fminf(h->volt_2r_cmd.q,vdc_fbk/SQRT_3*0.8f),-vdc_fbk/SQRT_3*0.8f);


            if (mode_flag == IF_mode) {
                trans_2rto2s(&(h->volt_2r_cmd),&(h->volt_2s_cmd),IF_angle_elec);    //dv
            }
            else if (mode_flag == snsrless_mode) {
                trans_2rto2s(&(h->volt_2r_cmd),&(h->volt_2s_cmd),theta_e_obsv);    //dv
            }
        case volt_mode:                                                         //dv
            if (h->ctrl_mode == volt_mode) {                                    //dv
                h->volt_2s_cmd.alpha = h->volt_2s_cmd_ext.alpha;                                       //？？？ 需修改为外部指令
                h->volt_2s_cmd.beta = h->volt_2s_cmd_ext.beta;                                        //？？？
            }                                                                   //dv
            svpwm2(h->htim,&(h->volt_2s_cmd),&(h->volt_3s_cmd));                //dv
            break;                                                              //dv
        case asc_mode:                                                          //dv
            asc(h->htim);                                                       //dv
            break;                                                              //dv
    }
}

void motor_ctrl_init(void) {
    // 俯仰通道
    pitch_chanel.ctrl_mode = spd_mode;
    pitch_chanel.volt_2s_cmd_ext.alpha = 1.f;
    pitch_chanel.volt_2s_cmd_ext.beta = 0.0f;
    pitch_chanel.curr_2r_cmd_ext.d = 0.0f;
    pitch_chanel.curr_2r_cmd_ext.q = 0.5f;
    pitch_chanel.spd_cmd_ext = 1000;
    pitch_chanel.htim = &(htim1);
    pitch_chanel.kp_spd = 0.002f;
    pitch_chanel.ki_spd = 0.001f;
    pitch_chanel.kp_pos = 100.f;
    pitch_chanel.spd_err_intg = 0.f;
    // pitch_chanel.Rs = 0.225818f;           //云台电机
    // pitch_chanel.Ld = 35.05e-6f;
    // pitch_chanel.Lq = 35.05e-6f;
    // pitch_chanel.psi_f = 0.00041697519f;

    // pitch_chanel.Rs = 0.02474f;         //小无刷电机
    // pitch_chanel.Ld = 2.123e-6f;
    // pitch_chanel.Lq = 2.123e-6f;
    // pitch_chanel.psi_f = 0.0003266366f;

    pitch_chanel.Rs = 0.04373f;              //dv        //大无刷电机
    pitch_chanel.Ld = 7.5e-6f;               //dv
    pitch_chanel.Lq = 7.5e-6f;               //dv
    pitch_chanel.psi_f = 0.0012f;            //dv

    // pitch_chanel.Rs = 0.08631f;                     //dv        //avata电机
    // pitch_chanel.Ld = 7.025e-6f;                    //dv
    // pitch_chanel.Lq = 7.025e-6f;                    //dv
    // pitch_chanel.psi_f = 0.00032997f;               //dv

    pitch_chanel.wc_curr = 2*M_PI*500;

    pitch_chanel.kp_id = pitch_chanel.Ld*pitch_chanel.wc_curr;
    pitch_chanel.ki_id = pitch_chanel.Rs*pitch_chanel.wc_curr;
    pitch_chanel.kp_iq = pitch_chanel.Lq*pitch_chanel.wc_curr;
    pitch_chanel.ki_iq = pitch_chanel.Rs*pitch_chanel.wc_curr;

    HAL_GPIO_WritePin(GPIOB,GPIO_PIN_0,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_1,GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_2,GPIO_PIN_SET);
}


void luenberger(void) {
    static float x_prev[4] = {0};
    float we_virtual = 0;
    omega_obsv_filted = lpf(&omega_obsv_lpf_handle,omega_obsv);
    if (mode_flag == IF_mode) {
        we_virtual = IF_omega_elec;
    }
    else if (mode_flag == snsrless_mode) {
        we_virtual = omega_obsv_filted;
    }
    // we_virtual = pitch_chanel.spd_fbk_filted;    // 需要换为电角速度
    // float K11 = -441;                                // 云台电机
    // float K12 = -we_virtual;
    // float K21 = we_virtual;
    // float K22 = -441;
    // float K31 = 0.000035f*we_virtual*we_virtual-315;
    // float K32 = 0.21f*we_virtual;
    // float K41 = -0.21f*we_virtual;
    // float K42 = K31;

    // float K11 = -5652;                                                  // 小无刷电机
    // float K12 = -we_virtual;
    // float K21 = we_virtual;
    // float K22 = -5652;
    // float K31 = 0.000002124f*we_virtual*we_virtual-19.1134;
    // float K32 = 0.01274f*we_virtual;
    // float K41 = -K32;
    // float K42 = K31;

    float K11 = 170;                                                  // 大无刷电机
    float K12 = -we_virtual;
    float K21 = we_virtual;
    float K22 = 170;
    float K31 = 0.0000075f*we_virtual*we_virtual-67.5225f;
    float K32 = 0.045f*we_virtual;
    float K41 = -K32;
    float K42 = K31;

    // float K11 = -6285;                                                  // avata电机
    // float K12 = -we_virtual;
    // float K21 = we_virtual;
    // float K22 = -6285;
    // float K31 = 0.000007027266f*we_virtual*we_virtual-63.2454f;
    // float K32 = 0.0421571f*we_virtual;
    // float K41 = -K32;
    // float K42 = K31;

    x[0] = x_prev[0] + TS_CTRL*(K11*pitch_chanel.curr_2s_fbk.alpha + K12*pitch_chanel.curr_2s_fbk.beta - K12*x_prev[1] + pitch_chanel.volt_2s_cmd.alpha/pitch_chanel.Ld - x_prev[2]/pitch_chanel.Ld - x_prev[0]*(K11 + pitch_chanel.Rs/pitch_chanel.Ld));
    x[1] = x_prev[1] + TS_CTRL*(K21*pitch_chanel.curr_2s_fbk.alpha + K22*pitch_chanel.curr_2s_fbk.beta - K21*x_prev[0] + pitch_chanel.volt_2s_cmd.beta/pitch_chanel.Ld - x_prev[3]/pitch_chanel.Ld - x_prev[1]*(K22 + pitch_chanel.Rs/pitch_chanel.Ld));
    x[2] = x_prev[2] - TS_CTRL*(K31*x_prev[0] - K32*pitch_chanel.curr_2s_fbk.beta - K31*pitch_chanel.curr_2s_fbk.alpha + K32*x_prev[1] + we_virtual*x_prev[3]);
    x[3] = x_prev[3] + TS_CTRL*(K41*pitch_chanel.curr_2s_fbk.alpha + K42*pitch_chanel.curr_2s_fbk.beta - K41*x_prev[0] - K42*x_prev[1] + we_virtual*x_prev[2]);

    x_prev[0] = x[0];
    x_prev[1] = x[1];
    x_prev[2] = x[2];
    x_prev[3] = x[3];


    float kp = 5000;
    float ki = 1000;
    float in = -x[2]*cosf(theta_e_obsv) - x[3]*sinf(theta_e_obsv);
    static float in_intg = 0;
    in_intg = in_intg + TS_CTRL*in;
    omega_obsv = kp*in + ki*in_intg;
    theta_e_obsv = theta_e_obsv + omega_obsv*TS_CTRL;
    theta_e_obsv = fmodf(theta_e_obsv,2*M_PI);
    theta_e_err = pitch_chanel.angle_elec - theta_e_obsv;
    if (theta_e_err < -M_PI) {
        theta_e_err = theta_e_err + 2*M_PI;
    }
    else if (theta_e_err > M_PI) {
        theta_e_err = theta_e_err - 2*M_PI;
    }
}

