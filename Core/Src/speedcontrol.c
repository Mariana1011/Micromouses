
#include "speedcontrol.h"

void speedcontrol_configure(ControlSpeed* pid, float KP, float KI, float KD, float valor_objetivo){
	pid->kP = KP;
	pid->kI = KI;
	pid->kD = KD;
	pid->vel_ref = valor_objetivo;
}


void speedcontrol_ajustarPWM(Pose* pose, ControlSpeed* pid){
    float velL = pose->velMotorL;
    float velR = pose->velMotorR;

    if (velL < 0) velL *= -1;
    if (velR < 0) velR *= -1;

    int32_t errorL = pid->vel_ref - velL;
    int32_t errorR = pid->vel_ref - velR;

    float dIn;
    int32_t ajuste;

    // Un solo integrador compartido (así lo tiene Juancho)
    // Motor izquierdo
    pid->i += pid->kI * (float)errorL;
    dIn = velL - pid->vel_ult;
    ajuste = (pid->kP * (float)errorL) + pid->i - (pid->kD * dIn);
    pid->CCRL = ajuste;

    // Motor derecho
    pid->i += pid->kI * (float)errorR;
    dIn = velR - pid->vel_ult;
    ajuste = (pid->kP * (float)errorR) + pid->i - (pid->kD * dIn);
    pid->CCRR = ajuste;

    pid->vel_ult = (velL + velR) / 2.0f; // esto debería estar al final (si no está, lo añadimos)
}


