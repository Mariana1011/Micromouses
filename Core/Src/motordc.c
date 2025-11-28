
#include "motordc.h"

float motordc_getpwm(float speed_mm_s)
{
    if (speed_mm_s <= 0.0f)
        return 0.0f;

    float ccr = 295.0f * speed_mm_s + 13500.0f;

    if (ccr < 0.0f)      ccr = 0.0f;
    if (ccr > 65535.0f)  ccr = 65535.0f;

    return ccr;
}

void motordc_set_motorR(uint32_t ccr){
	if (ccr == 0){
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 0);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 0);
	}else if (ccr > 0)
	{
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 1);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 0);
	}else {
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 0);
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 1);
	}
}

void motordc_set_motorL (uint32_t ccr){
	if (ccr == 0){
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, 0);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, 0);
	}else if (ccr > 0)
	{
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, 1);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, 0);
	}else {
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, 0);
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, 1);
	}
}

void motorR_set(int speed)
{
    if (speed == 0)
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 0);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 0);
        TIM10->CCR1 = 0;
        return;
    }

    if (speed > 0)   // ADELANTE
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 1);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 0);
        TIM10->CCR1 = speed;
    }
    else             // ATRÁS
    {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, 0);
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, 1);
        TIM10->CCR1 = -speed;
    }
}

void motorL_set(int speed)
{
    if (speed == 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, 0);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, 0);
        TIM3->CCR2 = 0;
        return;
    }

    if (speed > 0)   // ADELANTE
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, 1);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, 0);
        TIM3->CCR2 = speed;
    }
    else             // ATRÁS
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, 0);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, 1);
        TIM3->CCR2 = -speed;
    }
}
