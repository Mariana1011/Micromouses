
#include "ir.h"

// tx driver
void ir_OffAll(void){
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 0);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, 0);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, 0);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, 0);
}

void ir_Off(uint8_t pin){
	if(pin == 1) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 0);
	if(pin == 2) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, 0);
	if(pin == 3) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, 0);
	if(pin == 4) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, 0);
}

void ir_OnAll(void){
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 1);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, 1);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, 1);
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, 1);
}

void ir_On(uint8_t pin){
	if(pin == 1) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 1);
	if(pin == 2) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, 1);
	if(pin == 3) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14, 1);
	if(pin == 4) HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, 1);
}

//interpolaciones
#define N_DATOS 37
const float tabla_adc_1[N_DATOS] = {1047.2, 757.0, 544.5, 405.6, 300.5, 223.7, 169.1, 133.7, 101.1, 79.7, 62.9,
									50.1, 39.0, 32.8, 26.7, 21.8, 17.8, 14.6, 12.8, 10.9, 9.7, 8.0, 7.0, 5.9,
									5.4, 4.7, 3.8, 3.6, 3.1, 2.8, 2.4, 2.2, 2.0, 1.8, 1.5, 1.2, 1};

const float tabla_adc_2[N_DATOS] = {1599.9, 1272.5, 1250.0, 940.5, 736.6, 588.7, 469.5, 371.2, 298.4, 240.1, 196.5,
									160.5, 131.0, 112.6, 91.0, 77.3, 66.5, 55.5, 49.2, 41.1, 35.7, 32.3, 28.2, 24.0,
									21.3, 19.2, 17.1, 15.0, 13.0, 11.4, 10.7, 9.3, 8.1, 7.6, 7.1, 5.0, 4.0};

const float tabla_adc_3[N_DATOS] = {820.5, 738.8, 570.4, 457.3, 327.5, 240.2, 188.3, 142.9, 112.6, 87.5, 70.5,
									58.2, 47.7, 38.0, 31.8, 26.3, 21.1, 17.9, 14.1, 12.0, 10.0, 8.6, 7.8, 6.1,
									4.9, 4.7, 4.1, 3.8, 2.5, 2.3, 2.1, 1.8, 1.6, 1.2, 1.0, 0.5, 0.2};

const float tabla_adc_4[N_DATOS] = {1259.0, 1233.3, 1216.6, 1038.9, 880.2, 735.6, 599.8, 509.1, 413.7, 343.6, 281.3,
									236.5, 197.0, 165.7, 138.1, 119.1, 101.2, 87.2, 73.7, 63.9, 53.8, 47.9, 42.6, 36.8,
									33.0, 29.4, 26.0, 23.5, 20.6, 19.1, 16.7, 14.9, 13.5, 12.6, 11.4, 7.8, 5};


// distancias reales asociadas a los puntos:
const float tabla_dist[N_DATOS]   = {2.0f, 2.5f, 3.0f, 3.5f, 4.0f, 4.5f, 5.0f, 5.5f, 6.0f, 6.5f, 7.0f, 7.5f, 8.0f,
									8.5f, 9.0f, 9.5f, 10.0f, 10.5f, 11.0f, 11.5f, 12.0f, 12.5f, 13.0f, 13.5f, 14.0f,
									14.5f, 15.0f, 15.5f, 16.0f, 16.5f, 17.0f, 17.5f, 18.0f, 18.5f, 19.0f, 19.5f, 20.0f};

float interpolar(const float *tabla_adc, const float *tabla_dist, float dato)
{
    float x = dato;

    // Más cerca que el primer punto (muy grande, pegado a la pared)
    if (x >= tabla_adc[0]) {
        return tabla_dist[0];  // 2 cm
    }

    // Más lejos que el último punto (prácticamente sin pared)
    if (x <= tabla_adc[N_DATOS-1]) {
        return 20.0f;
    }

    // Busca en qué tramo cae x
    for (int i = 1; i < N_DATOS; i++) {
        if (x < tabla_adc[i-1] && x >= tabla_adc[i]) {
            float x0 = tabla_adc[i-1];
            float x1 = tabla_adc[i];
            float y0 = tabla_dist[i-1];
            float y1 = tabla_dist[i];

            float m = (y1 - y0) / (x1 - x0);   // pendiente
            return y0 + m * (x - x0);          // y = y0 + m(x - x0)
        }
    }

    return 20.0f;
}

float interpolacion1(float dato) {
    return interpolar(tabla_adc_1, tabla_dist, dato);
}

float interpolacion2(float dato) {
    return interpolar(tabla_adc_2, tabla_dist, dato);
}

float interpolacion3(float dato) {
    return interpolar(tabla_adc_3, tabla_dist, dato);
}

float interpolacion4(float dato) {
    return interpolar(tabla_adc_4, tabla_dist, dato);
}

/*
// rx driver
uint16_t ir_Read(uint8_t canal, ADC_HandleTypeDef *hadc){
	uint16_t v_adc;
	v_adc = ADC_SelectCH(hadc, canal);
	return v_adc;
}

float ir_Distance(uint8_t pin, float adc){
	float distance = 0;
	if(pin == 1) distance = interpolacion1(adc);
	if(pin == 2) distance = interpolacion2(adc);
	if(pin == 3) distance = interpolacion3(adc);
	if(pin == 4) distance = interpolacion4(adc);

	return distance;
}*/

