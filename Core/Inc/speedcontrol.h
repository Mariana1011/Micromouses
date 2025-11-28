
#ifndef INC_SPEEDCONTROL_H_
#define INC_SPEEDCONTROL_H_

#include <odometria.h>
#include "main.h"
#include "motordc.h"

typedef struct{
	float vel_ref;
	float CCRL;
	float CCRR;
	float vel_min;
	float vel_max;
	float vel_ult;
	float i;
	float kP;
	float kI;
	float kD;
} ControlSpeed;

void speedcontrol_configure(ControlSpeed* pid, float KP, float KI, float KD, float valor_objetivo);
void speedcontrol_ajustarPWM(Pose* pose, ControlSpeed* pid);

#endif /* INC_SPEEDCONTROL_H_ */
