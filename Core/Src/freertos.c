/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "rc.h"
#include "OLED.h"
#include "Encoder.h"
#include "Motor.h"
#include "MPU6050.h"
#include "string.h"
#include "stdlib.h"
#include "math.h"
#include "Pid.h"
#include "math.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
int16_t AX, AY, AZ, GX, GY, GZ;		//读取MPU6050的原始数

int8_t Mode = 1;   //控制正鿆解标志使


		

int16_t LeftPWM=0, RightPWM=0;			//左PWM，右PWM
int16_t AvePWM=0, DifPWM=0;				//平均PWM，差分PWM
int16_t SiteX,SiteY;

float LeftSpeed=0, RightSpeed=0;		//左鿟度，右�?�度
float AveSpeed=0, DifSpeed=0;			//平均速度，差分鿟�?

int16_t Xcoord,Ycoord;   //当前坐标
int16_t PreX,PreY;		//上次坐标
int16_t dX,dY;			//目标相对坐标

float PreAngle,Angle;//记录上次角度


float yaw,Preyaw; //当前和上次偏航角

	PID_t SpeedPID = {					
	.Kp = 0.45,						
	.Ki = 0.35,						
	.Kd = 0.25,						
	
	.OutMax =50,					
	.OutMin =-50,					
		
	.ErrorIntMax = 150,				
	.ErrorIntMin = -150,				
};
	
	PID_t TurnPID = {					
	.Kp = 1.0,						
	.Ki = 0.8,						
	.Kd = 0.1,						
	
	.OutMax = 30,					
	.OutMin = -30,					
	
	.ErrorIntMax = 20,				
	.ErrorIntMin = -20,				
};

	PID_t LocationPID = {
	.Kp = 0.8,						
	.Ki = 0.03,						
	.Kd = 0.05,						
	
	.OutMax = 50,					
	.OutMin = -40,					
	
	.ErrorIntMax = 100,				
	.ErrorIntMin = -100,

		
};		
		
	PID_t YawPID = {
	.Kp = 2.0,						
	.Ki = 0.05,						
	.Kd = 8.0,						
	
	.OutMax = 40,					
	.OutMin = -40,					
	
	.ErrorIntMax = 180,				
	.ErrorIntMin = -180,		
};		
		
		
//void WheelSpeedControl();
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for MPU6050Task */
osThreadId_t MPU6050TaskHandle;
const osThreadAttr_t MPU6050Task_attributes = {
  .name = "MPU6050Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow2,
};
/* Definitions for MotorTask */
osThreadId_t MotorTaskHandle;
const osThreadAttr_t MotorTask_attributes = {
  .name = "MotorTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow3,
};
/* Definitions for BlueToothTask */
osThreadId_t BlueToothTaskHandle;
const osThreadAttr_t BlueToothTask_attributes = {
  .name = "BlueToothTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow1,
};
/* Definitions for BLEQueue */
osMessageQueueId_t BLEQueueHandle;
const osMessageQueueAttr_t BLEQueue_attributes = {
  .name = "BLEQueue"
};
/* Definitions for MPU6050Queue */
osMessageQueueId_t MPU6050QueueHandle;
const osMessageQueueAttr_t MPU6050Queue_attributes = {
  .name = "MPU6050Queue"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartMPU6050receiveTask(void *argument);
void StartMotorTask(void *argument);
void StartBLEreceiveTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void configureTimerForRunTimeStats(void);
unsigned long getRunTimeCounterValue(void);

/* USER CODE BEGIN 1 */
/* Functions needed when configGENERATE_RUN_TIME_STATS is on */
__weak void configureTimerForRunTimeStats(void)
{

}

__weak unsigned long getRunTimeCounterValue(void)
{
return 0;
}
/* USER CODE END 1 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of BLEQueue */
  BLEQueueHandle = osMessageQueueNew (16, sizeof(BLEMessage*), &BLEQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of MPU6050Task */
  //MPU6050TaskHandle = osThreadNew(StartMPU6050receiveTask, NULL, &MPU6050Task_attributes);

  /* creation of MotorTask */
  MotorTaskHandle = osThreadNew(StartMotorTask, NULL, &MotorTask_attributes);

  /* creation of BlueToothTask */
  BlueToothTaskHandle = osThreadNew(StartBLEreceiveTask, NULL, &BlueToothTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartMPU6050receiveTask */
/**
  * @brief  Function implementing the MPU6050Task thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartMPU6050receiveTask */
void StartMPU6050receiveTask(void *argument)
{
  /* USER CODE BEGIN StartMPU6050receiveTask */
  /* Infinite loop */
  for(;;)
  { 

	  
	  
	  
    osDelay(50);
  }
  /* USER CODE END StartMPU6050receiveTask */
}

/* USER CODE BEGIN Header_StartMotorTask */
/**
* @brief Function implementing the MotorTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartMotorTask */
void StartMotorTask(void *argument)
{
  /* USER CODE BEGIN StartMotorTask */
	int8_t Mode = 0;
	PID_Init(&SpeedPID);
	PID_Init(&TurnPID);
	PID_Init(&LocationPID);
	PID_Init(&YawPID);
		
	//vTaskSuspend(MPU6050TaskHandle);
  /* Infinite loop */
  for(;;)
  {	
	 BLEMessage* message=NULL;
     osStatus_t stat = osMessageQueueGet(BLEQueueHandle,&message,0,0);
	 if((stat == osOK) && (message != NULL))
	 { 		 
		if(message->CmdType == 1)//蓝牙输入参数
		{
			
			
			switch (message->Cmd)
			{
				case(1):
				{
					LocationPID.Kp =message->Value ;
					OLED_ShowNum(1,1,LocationPID.Kp*100,5);
					break;
				}
				case(2):
				{
					
					LocationPID.Ki= message->Value;
					OLED_ShowNum(2,1,message->Value*100,5);
					break;
				}
				case(3):
				{
					LocationPID.Kd = message->Value;
					OLED_ShowNum(3,1,message->Value*100,5);
					break;
				}				
				default:
                {
					//缺省处理，待补充
				}
			}
					
		}
		else if(message->CmdType == 2)//蓝牙控制速度
		{
//			vTaskSuspend(MPU6050TaskHandle);
			
			SpeedPID.Target = message->LV  ;	
			TurnPID.Target = message->RH;
			OLED_ShowSignedNum(3,8,SpeedPID.Target,4);
			Mode = 1;
		}	
		
		else if(message->CmdType ==3)//运动学�?�解信息
		{
			PID_Init(&LocationPID);
			PID_Init(&YawPID);
			PreX = Xcoord;
			PreY = Ycoord;
			//取出目标位置信息
			Xcoord = message->X;
			Ycoord = message->Y;
			dX = Xcoord - PreX;//每次设置坐标执行一次
			dY = Ycoord - PreY;
			
			PreAngle = Angle;
			
			Angle = -(atan2(dY,dX)/ 3.14159 * 180);	
			
			yaw = Angle - PreAngle;
			if(yaw>180)
			{
				yaw = 360-yaw;
			}
			if(yaw<-180)
			{
				yaw  =360+yaw;
			}
			YawPID.Target = 0;
			YawPID.Actual = 0;
			LocationPID.Target = sqrt(dX*dX+dY*dY);
			
			Mode = 2;			
		}
		
		free(message);
 		
	 }
    //运动控制
	//用这个代替下面一段代码
//    WheelSpeedControl();


	LeftSpeed =(3.14*6.5*Encoder_Get(1))/48/13/4/0.05;//读取编码器忼换算鿟度，单位cm/s
	RightSpeed =(3.14*6.5*Encoder_Get(2))/48/13/4/0.05;

	OLED_ShowSignedNum(1,8,LeftSpeed,4);
	OLED_ShowSignedNum(2,8,RightSpeed,4);
	AveSpeed = (LeftSpeed + RightSpeed)/2.0;//平均速度
	DifSpeed = LeftSpeed - RightSpeed;//差分速度
	 
    /*运动学正解*/	 
	//取实际速度
	if(Mode == 1)
	{		 

		SpeedPID.Actual = AveSpeed;
		 
		//取实际转角
		TurnPID.Actual = DifSpeed;

		//重新设置速度
		PID_Update(&SpeedPID);
		PID_Update(&TurnPID);
		AvePWM = SpeedPID.Out;			
		DifPWM = TurnPID.Out;
		 //Serial_Printf("%f,%f,%f/r/n",AveSpeed,SpeedPID.Target,SpeedPID.Out);
		 Serial_Printf("[plot,%d,%d]",(int16_t)DifSpeed,(int16_t)TurnPID.Target);
	}




	/*运动学逆解*/
		
	//信息处理	
	if(Mode == 2)
	{
	

		MPU6050_GetData(&AX, &AY, &AZ, &GX, &GY, &GZ);

		Preyaw = yaw;
		yaw = 	YawUpdate(Preyaw,0.05,(GZ-17))*0.95-DifSpeed*0.05*0.05/16.8;//互补滤波算偏航角
		YawPID.Actual = yaw;
		PID_Update(&YawPID);
		
		LocationPID.Actual += 0.05*AxUpdate(0.05,AX)+0.95*AveSpeed*0.05;//互补滤波算距离		
		
		if(YawPID.Error0 <=3.5&&YawPID.Error0 >=-3.5)
		{
			if(YawPID.Error0 <=3&&YawPID.Error0 >=-3)
			{
			YawPID.Out = 0;		
			}
			PID_Update(&LocationPID);	
			SpeedPID.Actual = AveSpeed;
			PID_Update(&SpeedPID);
			AvePWM = SpeedPID.Out; 
			SpeedPID.Target = LocationPID.Out;
		}
		DifPWM =  -YawPID.Out;
		
		OLED_ShowSignedNum(3,8,LocationPID.Target,5);
		OLED_ShowSignedNum(4,1,YawPID.Target,5);
		OLED_ShowSignedNum(4,8,LocationPID.Out,5);
		if(LocationPID.Error0<=3 && LocationPID.Error0>= -3)
		{
			LocationPID.Out =0;
			
		}
	}


	//输出
	LeftPWM = AvePWM + DifPWM / 2;		//由平均PWM和差分PWM计算得到左轮PWM
	RightPWM = AvePWM - DifPWM / 2;		//由平均PWM和差分PWM计算得到右轮PWM

	if (LeftPWM > 100) {LeftPWM = 100;} else if (LeftPWM < -100) {LeftPWM = -100;}
	if (RightPWM > 100) {RightPWM = 100;} else if (RightPWM < -100) {RightPWM = -100;}

	if(LeftPWM>10){LeftPWM -= 1;}   	else if(LeftPWM<-10){LeftPWM += 1;}
		
	Motor_SetPWM(1, LeftPWM);		//LeftPWM输出给左轮电朿
	Motor_SetPWM(2, RightPWM);		//RightPWM输出给右轮电朿
	 //Serial_Printf("[plot,%f,%f]",LocationPID.Target,LocationPID.Actual);
	
    osDelay(50);
  }
  /* USER CODE END StartMotorTask */
}
/*蓝牙信息接收*/
/* USER CODE BEGIN Header_StartBLEreceiveTask */
/**
* @brief Function implementing the BlueToothTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartBLEreceiveTask */
void StartBLEreceiveTask(void *argument)
{
  HAL_UART_Receive_IT(&huart1, &ByteRecv, 1);
  /* USER CODE BEGIN StartBLEreceiveTask */

  /* Infinite loop */
  for(;;)
  { 
	
//	OLED_ShowSignedNum(4,8,rand(),5);
	if (Serial_RxFlag == 1)
	{		
		char *Tag = strtok(Serial_RxPacket, ",");
			BLEMessage* message = malloc(sizeof(BLEMessage));
			memset(message, 0, sizeof(BLEMessage));
		if (strcmp(Tag, "slider") == 0)
		{
			message->CmdType =1;
			message->Cmd = atoi(strtok(NULL, ","));
			message->Value = atof(strtok(NULL, ","));
			
		}	
			
		else if (strcmp(Tag, "joystick") == 0)
		{			
			message->CmdType = 2;
			message->Cmd = 0;
			message->LH = atof(strtok(NULL, ","));
			message->LV = atof(strtok(NULL, ","));
			message->RH = atof(strtok(NULL, ","));
			message->RV = atof(strtok(NULL, ","));
			//OLED_ShowNum(4,1,message->LH,5);
		}
		else if(strcmp(Tag,"Location") ==0)
		{
			message->CmdType = 3;
			message->Cmd = 0;
			message-> X = atoi(strtok(NULL, ","));
			message-> Y = atoi(strtok(NULL, ","));			
		}
		if(message->CmdType>0)
		{
		   osMessageQueuePut(BLEQueueHandle,(&message),0,0);
		}
		else
		{
			free(message);
		}
		Serial_RxFlag = 0;
	}
	
    osDelay(1);
	
 }
  /* USER CODE END StartBLEreceiveTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
// 核心函数：轮速PID控制（你调用的WheelSpeedControl）

//}
/* USER CODE END Application */

