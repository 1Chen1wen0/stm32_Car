#include "stdint.h"
#ifndef __RC_H
#define __RC_H

extern char Serial_RxPacket[];
extern uint8_t Serial_RxFlag;
extern uint8_t ByteRecv;
void hhSerialSendByte(uint8_t Byte);
void hhSerialSendString(char * mString);
void hhSerial_SendNumber(uint32_t Number, uint8_t Length);
void Serial_Printf(char *format, ...);
uint8_t Serial_GetRxFlag(void);

typedef struct{
	uint8_t CmdType;
	uint8_t Cmd;
	
	float Value;
	
	float LH; 
	float LV; 
	float RH; 
	float RV;
	
	int16_t X; 
	int16_t Y;
	
}BLEMessage;

#endif
