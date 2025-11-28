
#ifndef INC_IR_H_
#define INC_IR_H_

#include "main.h"
#include "adc_custom.h"

//tx driver


void ir_OffAll(void);
void ir_Off(uint8_t);
void ir_OnAll(void);
void ir_On(uint8_t);

//rx driver

//uint16_t ir_Read(uint8_t, ADC_HandleTypeDef* );
float ir_Distance(uint8_t, float);

#endif /* INC_IR_H_ */

