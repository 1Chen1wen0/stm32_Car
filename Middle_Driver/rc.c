#include "rc.h"
#include "main.h"
#include "cmsis_os.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include <stdarg.h>
#include "stdio.h"
void hhSerialSendByte(uint8_t Byte){
HAL_UART_Transmit(&huart1, &Byte, 1, HAL_MAX_DELAY);
}

void hhSerialSendArray(uint8_t *Array,uint16_t Length){
for(uint16_t i=0;i<Length;i++){
hhSerialSendByte(Array[i]);
}
}

void hhSerialSendString(char * mString){
for(uint16_t i=0;mString[i]!='\0';i++){
hhSerialSendByte(mString[i]);
}
}

uint32_t Serial_Pow(uint32_t X, uint32_t Y)
{
uint32_t Result = 1;
while (Y --)
{
Result *= X;
}
return Result;
}

void hhSerial_SendNumber(uint32_t Number, uint8_t Length)
{
uint8_t i;
for (i = 0; i < Length; i ++)
{
hhSerialSendByte(Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
}
}


uint8_t Serial_RxFlag;
uint8_t Serial_GetRxFlag(void)
{
if (Serial_RxFlag == 1)
{
Serial_RxFlag = 0;
return 1;
}
return 0;
}

 void Serial_Printf(char *format, ...)
{
char String[100];
va_list arg;
va_start(arg, format);
vsprintf(String, format, arg);
va_end(arg);
hhSerialSendString(String);
}


uint8_t Serial_RxFlag;

uint8_t ByteRecv;
char Serial_RxPacket[100];
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
     if (huart == &huart1)
    {
            static uint8_t RxState = 0;
            static uint8_t pRxPacket = 0;
        if (RxState == 0)
        {
            if ((ByteRecv == '[') && Serial_RxFlag == 0)//把数据读取走后才接收下一个数据包防止粘包问题

            {
                RxState = 1;
                pRxPacket = 0;
            }

        }
        else if (RxState == 1)
        {
            if (ByteRecv == ']')

            {
                RxState = 0;
                Serial_RxPacket[pRxPacket] = '\0';//字符串必须带'\0'作为结束标志
                Serial_RxFlag = 1;
            }
            else
            {
                Serial_RxPacket[pRxPacket] = ByteRecv;
                pRxPacket ++;
            }
        }

        HAL_UART_Receive_IT(&huart1, &ByteRecv, 1);

    }
}






