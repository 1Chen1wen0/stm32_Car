#include "main.h"
#include "cmsis_os.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "Motor.h"
void MotorInit(void)
{
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
	Motor_SetPWM(1, 0);
    Motor_SetPWM(2, 0);
}


void Motor_SetPWM(uint8_t n,int8_t Speed){


if(n==1){
if (Speed >= 0)
{

HAL_GPIO_WritePin(GPIOB, BIN1_Pin, GPIO_PIN_RESET);
HAL_GPIO_WritePin(GPIOB, BIN2_Pin, GPIO_PIN_SET);
__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,Speed);
}
else
{

HAL_GPIO_WritePin(GPIOB, BIN1_Pin,GPIO_PIN_SET );
HAL_GPIO_WritePin(GPIOB, BIN2_Pin, GPIO_PIN_RESET);
__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2,-Speed);
}
}
else if(n==2){
if (Speed >= 0)
{

HAL_GPIO_WritePin(GPIOB, AIN1_Pin, GPIO_PIN_RESET);
HAL_GPIO_WritePin(GPIOB, AIN2_Pin, GPIO_PIN_SET);
__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,Speed);
}
else
{

HAL_GPIO_WritePin(GPIOB, AIN1_Pin,GPIO_PIN_SET) ;
HAL_GPIO_WritePin(GPIOB, AIN2_Pin, GPIO_PIN_RESET);
__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,-Speed);
   }
  }
}

