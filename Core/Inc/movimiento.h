
#ifndef INC_MOVIMIENTO_H_
#define INC_MOVIMIENTO_H_

#include <odometria.h>
#include <speedcontrol.h>
#include <trapezoidal.h>
#include "main.h"
#include "motordc.h"

typedef struct{

	uint8_t acelera;
	uint8_t mantenga;
	uint8_t desacelera;
	uint32_t time_s;

} Move;

void movimiento_lineal(float distance, float vel_max, float aceleracion, Pose * pose, Move * move, ControlSpeed * pid);

void movimiento_angular(float grados, float vel, Pose *pose);

#endif /* INC_MOVIMIENTO_H_ */
