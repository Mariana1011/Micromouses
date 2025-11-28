
#include "movimiento.h"

int32_t trimR = 5000;

void movimiento_lineal(float distance, float vel_max, float aceleracion, Pose *pose, Move *move, ControlSpeed *pid) {

    float d_acel  = trapezoidal_GetDistanceAc(aceleracion, vel_max);
    float d_const = trapezoidal_GetDistanceCte(distance , d_acel);
    TIM5->CNT = 0;
    move->time_s = 0;

    // -----------------------
    // FASE 1 – ACELERAR
    // -----------------------

    while (pose->avanceLineal <= d_acel) {

    	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, 1);
        move->time_s += TIM5->CNT;
        uint32_t ccr_value =
            motordc_getpwm(aceleracion * (move->time_s / 1000000.0f));

        TIM3->CCR2 = ccr_value;
        TIM10->CCR1 = ccr_value;

        motordc_set_motorL(ccr_value);
        motordc_set_motorR(ccr_value);

        move->acelera = 1;
    }
    move->acelera = 0;

    // -----------------------
    // FASE 2 – CONSTANTE (PID)
    // -----------------------
    while (pose->avanceLineal <= d_const) {

        speedcontrol_ajustarPWM(pose, pid);
        uint32_t base = motordc_getpwm(pid->vel_ref);


        TIM3->CCR2 = base + pid->CCRL;
        TIM10->CCR1 = base + pid->CCRR + trimR;

        motordc_set_motorL(base + pid->CCRL);
        motordc_set_motorR(base + pid->CCRR + trimR);

        move->mantenga = 1;
    }
    move->mantenga = 0;

    // -----------------------
    // FASE 3 – DESACELERAR
    // -----------------------
    TIM5->CNT = 0;
    move->time_s = 0;

    while (pose->velLineal > 0.0f) {

        move->time_s += TIM5->CNT;
        uint32_t ccr_value =
            motordc_getpwm(-aceleracion * (move->time_s / 1000000.0f) + vel_max);


        TIM3->CCR2 = ccr_value;
        TIM10->CCR1 = ccr_value;

        motordc_set_motorL(ccr_value);
        motordc_set_motorR(ccr_value);

        move->desacelera = 1;
    }
    move->desacelera = 0;

    // -----------------------
    // STOP
    // -----------------------
    motordc_set_motorL(0);
    motordc_set_motorR(0);
    TIM3->CCR2 = 0;
    TIM10->CCR1 = 0;

    odometria_reset(pose);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, 0);
}


void movimiento_angular(float grados, float vel, Pose *pose)
{
    float objetivo = grados * (M_PI/180.0f);
    pose->theta = 0;

    // L atrás, R adelante ⇒ giro antihorario
    motorL_set(-vel);
    motorR_set( vel );


    while (fabs(pose->theta) < fabs(objetivo))
    	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, 1);
        HAL_Delay(10);

    motorL_set(0);
    motorR_set(0);

    odometria_reset(pose);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, 0);
}



