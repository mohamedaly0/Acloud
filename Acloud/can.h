#ifndef __CAN_H
#define	__CAN_H


#include "stm32f10x.h" 
#include "stm32f10x_can.h"
void CAN_INIT(u16 bond_khz, u16 filterIdHigh, u16 filterIdLow, u16 filterMaskIdHigh, u16 filterMaskIdLow);
void can_tx(u8 Data1,u8 Data2);
void CAN_NVIC_Configuration(void);
void CAN_GPIO_Config(void);
void Can_TxByte(unsigned char*Msg,u8 len,u32 stdId,u32 extId);


#define CAN_RX_BUFF_SIZE    8     //free to change can data length
extern unsigned char Can_RxBuff[CAN_RX_BUFF_SIZE];
#endif /* __CAN_H */


