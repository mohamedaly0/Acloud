#ifndef __ACLOUD_H
#define __ACLOUD_H
#include "sys.h"
#include "time.h"   


#define  version   1.04


extern uint32_t Max_ACKdelay_time;    //30s

extern char Slave_Received_ACK_Successfully_flag;
extern char ALC3_warning_flag;  //Activate the alarm. Once the slave receives ACK, will start flashing the combination of lights indicating alarm
extern char DOWN_UP_LED_flag;   //if push down/up button   free output LED flash
extern float Starting_voltage;  //The value of the startup voltage, can be use to monitor the status of Slave's battery
extern float measured_voltage;  //Real-time voltage, which can be used for debugging


extern char mode_SM;
extern uint32_t DOWN_land0_31;
extern uint32_t DOWN_land32_63;
extern uint32_t DOWN_land64_95;
extern uint32_t DOWN_land96_127;

extern uint32_t UP_land0_31;
extern uint32_t UP_land32_63;
extern uint32_t UP_land64_95;
extern uint32_t UP_land96_127;



 void all_config(void); 
 void all_run(void); 
 void do_tim2(void); 
 void do_tim3(void); 
 


extern char slave_send_flag;
extern char floor_calling_value;
extern char floor_10N;
extern char floor_1N;
extern char floor_all;


extern char USART1_change_flag;
extern char USART1_autoclear_flag;


extern char USART2_change_flag;
extern char USART2_autoclear_flag;
extern uint32_t USART2_autoclear1_time;
extern uint32_t USART2_autoclear2_time;


extern uint32_t land0_31;
extern uint32_t land32_63;
extern uint32_t land64_95;
extern uint32_t land96_127;

int check_modbus_frame(unsigned char *buffer, int length);
void RS485_Send(unsigned char* data, u8 len);
void RX_master(void);
void send_slave(void);
void RX_slave_check(void);
void send_master(void);
void timer_delay_ms(uint16_t ms);
void ADC_INIT(void);
float Get_VDD_Voltage(void);
void Slave_Poweroff(void);
void LED_flash_1s(void);
unsigned int my_rand(void);

#endif





