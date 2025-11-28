
#ifndef INC_TRAPEZOIDAL_H_
#define INC_TRAPEZOIDAL_H_

#include "main.h"

float trapezoidal_GetDistanceAc (float aceleracion, float v_max);
float trapezoidal_GetDistanceCte (float d_deseada, float d_aceleracion);

float trapezoidal_GetAmplitudeAc (float aceleracion, float val_max);
float trapezoidal_GetAmplitudeCte (float Amp_deseada, float Amp_aceleracion);

#endif /* INC_TRAPEZOIDAL_H_ */
