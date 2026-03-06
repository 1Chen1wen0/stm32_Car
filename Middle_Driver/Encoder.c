#include "main.h"
#include "cmsis_os.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"


void EncoderInit(void)
{
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
	HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
}

/**
  * 函    数：获取编码器的增量值
  * 参    数：n 指定左电机还是右电机，范围：1（左电机），2（右电机）
  * 返 回 值：自上此调用此函数后，编码器的增量值
  */
int16_t Encoder_Get(uint8_t n)
{   
	/*使用Temp变量作为中继，目的是返回CNT后将其清零*/
	int16_t Temp;
	if (n == 1)					//指定左电机
	{
	Temp=__HAL_TIM_GET_COUNTER(&htim4);
	__HAL_TIM_SET_COUNTER(&htim4,0);
		return -Temp;			//返回TIM3（左电机编码器）CNT增量值
	}
	else if (n == 2)			//指定右电机
	{
	Temp=__HAL_TIM_GET_COUNTER(&htim3);
	__HAL_TIM_SET_COUNTER(&htim3,0);
		return Temp;			//返回TIM4（右电机编码器）CNT增量值
	}
	return 0;		//参数n非法，默认返回0
}
