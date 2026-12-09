#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "sys.h" 
#include "stm32f10x_dma.h"


#define RS485_RX_BUFF_SIZE    9     //free to change RS485 RX data length
extern unsigned char 	RS485_USART2_ReceiveData[RS485_RX_BUFF_SIZE];	

void RS485_init(u32 bound, uint16_t parity);
void cloud_init(u32 bound);


void USART2_DMA_Config(void);
void USART1_DMA_Config(void);
void Usart_SendByte( USART_TypeDef * pUSARTx, uint8_t ch);
void Usart_SendString( USART_TypeDef * pUSARTx, char *str);


void USART1_SEND_CONF(void);
void USART1_SEND_DATA(void);

void USART2_SEND_CONF(void);
void USART2_SEND_DATA(void);

void TX_X8_TO_CLOUD( char* new, char* old, int length);
void RX_CLOUD_TO_X8( char* new, char* old, int length);

#define     DATA_SIZE    5 
extern unsigned char  	Cloud_USART1_ReceiveData[DATA_SIZE];
extern unsigned char  	PRE_Cloud_USART1_ReceiveData[DATA_SIZE];


#define USART1_SEN_LEN       8
extern  char  USART1_SEND_Buff[USART1_SEN_LEN];
extern unsigned int Usart1_SendLen;

#define USART2_SEN_LEN       39
extern  char  USART2_SEND_Buff[USART2_SEN_LEN];
extern unsigned int Usart2_SendLen;

extern char AUX_flag;
extern char TWO_TX_flag;

extern char USART1_change_flag;
extern int USART1_change1_time;
extern int USART1_change2_time;

extern char USART2_change_flag;
extern int USART2_change1_time;
extern int USART2_change2_time;

void USART1_clear(void); 
void USART2_clear(void); 
extern char RxCounter_USART1; 
extern char RxCounter_USART2;

extern char PRE_RxCounter_USART1; 
extern char PRE_RxCounter_USART2; 
#endif

