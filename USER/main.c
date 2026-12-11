#include "stdlib.h"
#include "string.h"
#include "acloud.h"
#include "led.h"
#include "wdg.h"
#include "usart.h"	
#include "can.h"	

unsigned char RS485_SEND_Buff[39]={0};  //free array that can be changed from 7 to other lengths
unsigned char RS485_RxBuff[RS485_RX_BUFF_SIZE]={0};  //free array that can be changed to other lengths in usart.h
uint32_t count_RS485_time;   //free use for RS485 time
unsigned char CAN_SEND_Buff[8]={0};  //free array that can be changed from 8 to other lengths
unsigned char Can_RxBuff[CAN_RX_BUFF_SIZE]={0};   //free array that can be changed to other lengths in can.h
uint32_t count_CAN_time;   //free use for CAN time
char RS485_RX_HMI_value;
char CAN_RX_test_value;
char HMI_Target_Floor;

// Acloud driver 1.04 timeout counter, incremented by do_tim2().
extern volatile uint32_t slave_sendwait_time;

 int main(void)

 {	   		
    Max_ACKdelay_time = 30000;  //30s Maximum Slave power-on time
	 
    all_config(); 

    IWDG_Init(64, 1250);     //When you are debugging, you need to comment out this watchdog

	 
	 
	if(mode_SM == 2)  //1 Slave     2 Master
	{
	 

//-------RS485-------********************************************************************free use: Example	 	 
	  RS485_init(115200, USART_Parity_No);    
  //RS485_init(Bond, None/odd/even);    	 

	 
//-------CAN-------********************************************************************free use: Example	  	 
	  CAN_INIT(100, 0x591, 0x000, 0xffff, 0xfff0);
  //CAN_INIT(100k Bond_khz, FilterIdHigh, FilterIdLow, FilterMaskIdHigh, FilterMaskIdLow);     //CAN Initialization 		 
	 
	}
			 
	
for(;;) {

	
    all_run();
	
	
  if(mode_SM == 1)  //1 Slave     2 Master
	{
	
		
		 if(Starting_voltage < 2.99)  //startup voltage, can be use to monitor the status of Slave's battery
		 {		                       
     // In the future, if the voltage drops below a certain level, data will be sent to the Master, and the Master will then send the battery low indicator to the screen.
		 }  
		
		 
	  if(DOWN_UP_LED_flag == 1)     //if push down button, flash LED2
	  {
	    if(slave_sendwait_time < 27000)
	    {
	      OUT_LED1 = 0;
		 	OUT_LED2 = 1;
	    }
	  }
	  else if(DOWN_UP_LED_flag == 2)   //if push up button, flash LED2
	  {
	    if(slave_sendwait_time < 27000)
	    {
	      OUT_LED1 = 0;
		 	OUT_LED2 = 1;
	    }
	  }
		
		
		
		if(Slave_Received_ACK_Successfully_flag == 1)    //if Master's sendback normal ACK
		{
		  Slave_Poweroff();
		}
		
		else if(Slave_Received_ACK_Successfully_flag == 2)     //if Master's sendback ACK including alarm
		{
		  OUT_LED1 = 0;
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
		  LED_flash_1s();
      Slave_Poweroff();	
		}
		else
		{
		  uint32_t elapsed = slave_sendwait_time;
		  if(elapsed >= 30000)
		  {
		    OUT_LED1 = 0;
		    Slave_Poweroff();
		  }
		  else if(elapsed < 27000)
		    OUT_LED1 = 0;
		}
		
	}
	
	
	else if(mode_SM == 2)  //1 Slave     2 Master
	{
				
			OUT_LED4 = 1;  //debug
		
  	if(RS485_RX_HMI_value == 0x33)    //485 ack_data = bytearray([0x03, 0x41, 0x42, 0x43, HMI_value, target_floor, 0x44])
			ALC3_warning_flag = 1;   // if HMI_value == 0x33, Activate the alarm. Once the slave receives ACK, will start flashing the combination of lights indicating alarm
	     
		
    ///////////////////////////////////////use for debug
//		if ((DOWN_land0_31 & 0x01) && !(UP_land0_31 & 0x01)) {
// 		   OUT_LED1 = 1;
//		}

//		if ((DOWN_land0_31 & 0x02) && !(UP_land0_31 & 0x02)) {
// 		   OUT_LED2 = 1;
//		}

//		if ((DOWN_land0_31 & 0x04) && !(UP_land0_31 & 0x04)) {
//   		 OUT_LED3 = 1;
//		}

//		if ((DOWN_land0_31 & 0x08) && !(UP_land0_31 & 0x08)) {
//    	 OUT_LED4 = 1;
//		}
    ///////////////////////////////////////use for debug
	
		
						 	  if (HMI_Target_Floor <= 31) {
                // 0-31
                DOWN_land0_31 &= ~(1U << HMI_Target_Floor);
							   UP_land0_31 &= ~(1U << HMI_Target_Floor);
            }
            else if (HMI_Target_Floor >= 32 && HMI_Target_Floor <= 63) {
                // 32-63
                DOWN_land32_63 &= ~(1U << (HMI_Target_Floor - 32));
							   UP_land32_63 &= ~(1U << (HMI_Target_Floor - 32));
            }
            else if (HMI_Target_Floor >= 64 && HMI_Target_Floor <= 95) {
                // 64-95
                DOWN_land64_95 &= ~(1U << (HMI_Target_Floor - 64));
							   UP_land64_95 &= ~(1U << (HMI_Target_Floor - 64));
            }
            else if (HMI_Target_Floor >= 96 && HMI_Target_Floor <= 127) {
                // 96-127
                DOWN_land96_127 &= ~(1U << (HMI_Target_Floor - 96));
							   UP_land96_127 &= ~(1U << (HMI_Target_Floor - 96));
            }	
		
		
			

	
	//-------RS485-------********************************************************************free use: Example		

    if(count_RS485_time >= 500)	    //Communicate with the screen every 0.5 seconds.
		{
	  RS485_SEND_Buff[0] = 0x02;
	  RS485_SEND_Buff[1] = 0x31;
		RS485_SEND_Buff[2] = 0x32;
		RS485_SEND_Buff[3] = 0x33;

		// RS485_SEND_Buff[4-7]: DOWN_land0_31 
		RS485_SEND_Buff[4] = (DOWN_land0_31 >> 0) & 0xFF;
		RS485_SEND_Buff[5] = (DOWN_land0_31 >> 8) & 0xFF;
		RS485_SEND_Buff[6] = (DOWN_land0_31 >> 16) & 0xFF;
		RS485_SEND_Buff[7] = (DOWN_land0_31 >> 24) & 0xFF;

		// RS485_SEND_Buff[8-11]: DOWN_land32_63 
		RS485_SEND_Buff[8] = (DOWN_land32_63 >> 0) & 0xFF;
		RS485_SEND_Buff[9] = (DOWN_land32_63 >> 8) & 0xFF;
		RS485_SEND_Buff[10] = (DOWN_land32_63 >> 16) & 0xFF;
		RS485_SEND_Buff[11] = (DOWN_land32_63 >> 24) & 0xFF;

		// RS485_SEND_Buff[12-15]: DOWN_land64_95 
		RS485_SEND_Buff[12] = (DOWN_land64_95 >> 0) & 0xFF;
		RS485_SEND_Buff[13] = (DOWN_land64_95 >> 8) & 0xFF;
		RS485_SEND_Buff[14] = (DOWN_land64_95 >> 16) & 0xFF;
		RS485_SEND_Buff[15] = (DOWN_land64_95 >> 24) & 0xFF;

		// RS485_SEND_Buff[16-19]: DOWN_land96_127 
		RS485_SEND_Buff[16] = (DOWN_land96_127 >> 0) & 0xFF;
		RS485_SEND_Buff[17] = (DOWN_land96_127 >> 8) & 0xFF;
		RS485_SEND_Buff[18] = (DOWN_land96_127 >> 16) & 0xFF;
		RS485_SEND_Buff[19] = (DOWN_land96_127 >> 24) & 0xFF;

		// RS485_SEND_Buff[20-23]: UP_land0_31 
		RS485_SEND_Buff[20] = (UP_land0_31 >> 0) & 0xFF;
		RS485_SEND_Buff[21] = (UP_land0_31 >> 8) & 0xFF;
		RS485_SEND_Buff[22] = (UP_land0_31 >> 16) & 0xFF;
		RS485_SEND_Buff[23] = (UP_land0_31 >> 24) & 0xFF;

		// RS485_SEND_Buff[24-27]: UP_land32_63 
		RS485_SEND_Buff[24] = (UP_land32_63 >> 0) & 0xFF;
		RS485_SEND_Buff[25] = (UP_land32_63 >> 8) & 0xFF;
		RS485_SEND_Buff[26] = (UP_land32_63 >> 16) & 0xFF;
		RS485_SEND_Buff[27] = (UP_land32_63 >> 24) & 0xFF;

		// RS485_SEND_Buff[28-31]: UP_land64_95 
		RS485_SEND_Buff[28] = (UP_land64_95 >> 0) & 0xFF;
		RS485_SEND_Buff[29] = (UP_land64_95 >> 8) & 0xFF;
		RS485_SEND_Buff[30] = (UP_land64_95 >> 16) & 0xFF;
		RS485_SEND_Buff[31] = (UP_land64_95 >> 24) & 0xFF;

		// RS485_SEND_Buff[32-35]: UP_land96_127 
		RS485_SEND_Buff[32] = (UP_land96_127 >> 0) & 0xFF;
		RS485_SEND_Buff[33] = (UP_land96_127 >> 8) & 0xFF;
		RS485_SEND_Buff[34] = (UP_land96_127 >> 16) & 0xFF;
		RS485_SEND_Buff[35] = (UP_land96_127 >> 24) & 0xFF;			
		
		RS485_SEND_Buff[36] = 0x34;	
			
	 
    RS485_Send(RS485_SEND_Buff,37);
			//RS485_Send(Array, Length(have include 2 CRC, real Length is: 37+2 = 39));	  //every 1s Send RS485 Data
			
		count_RS485_time = 0;
		}
	 
	 	if(USART2_change_flag==1)
	  {
	
	   if(RS485_USART2_ReceiveData[0]==0x03 && RS485_USART2_ReceiveData[1]==0x41 && RS485_USART2_ReceiveData[2]==0x42 && RS485_USART2_ReceiveData[3]==0x43 && RS485_USART2_ReceiveData[6]==0x44)
     {
			
       if (check_modbus_frame(RS485_USART2_ReceiveData, 9)) {    //if pass check crc
        			

				  RS485_RX_HMI_value = RS485_USART2_ReceiveData[4];
				  HMI_Target_Floor = RS485_USART2_ReceiveData[5];
				 
//				 if(HMI_Target_Floor != 0)
				 	  OUT_LED3 = ~OUT_LED3;     //After receiving the correct array, perform the desired action
				 
				 				 			 
						
		  	  USART2_clear() ;	 //Clear the receiving array
			
      } else {
               USART2_clear() ;
             }

      } else {
               USART2_clear() ;
             }						
	
	     USART2_change_flag = 0;
	  }
	 
//-------RS485-------********************************************************************free use: Example	 	 	 
	 	 	 
 
////-------CAN-------********************************************************************free use: Example	  
//    if(count_CAN_time >= 500)	
//		{		
//	 	 CAN_SEND_Buff[0]=0x31;
//		 CAN_SEND_Buff[1]=0x03;
//		 CAN_SEND_Buff[2]=0x44;
//		 CAN_SEND_Buff[3]=0x00;
//		 CAN_SEND_Buff[4]=0x01;
//		 CAN_SEND_Buff[5]=0x00;

//	   Can_TxByte(CAN_SEND_Buff,6,0x591,0x0000);
//   //Can_TxByte(Array, Length, StdId, ExtId);	  //every 0.5s Send Can Data
//			
//	 	 count_CAN_time = 0;
//	 	}
//	
//	 	 if((Can_RxBuff[0]==0x31)&&(Can_RxBuff[1]==0x03)&&(Can_RxBuff[2]==0x44)&&(Can_RxBuff[3]==0x00)&&(Can_RxBuff[4]==0x01))
//			 {
//				  int ix;
//				 
//			 	  OUT_LED2 = 1;     //After receiving the correct array, perform the desired action
//				  CAN_RX_test_value = Can_RxBuff[5];
//			 
//			  	for(ix=0;ix<CAN_RX_BUFF_SIZE;ix++)
//	        {
//	          Can_RxBuff[ix]=0x00;    //Clear the receiving array
//	        }            
//			 }			 
////-------CAN-------********************************************************************free use: Example	
	
   }
 }
}





void TIM2_IRQHandler(void)
{
	    if ( TIM_GetITStatus(TIM2 , TIM_IT_Update) != RESET ) {
        TIM_ClearITPendingBit(TIM2 , TIM_FLAG_Update);
              do_tim2();

              // Keep flashing while all_run() is blocked in a retry delay.
              if(mode_SM == 1 && Slave_Received_ACK_Successfully_flag == 0)
              {
                uint32_t elapsed = slave_sendwait_time;
                if(elapsed >= 27000 && elapsed < 30000)
                {
                  OUT_LED2 = 0;
                  OUT_LED1 = ((elapsed - 27000) / 500) % 2 == 0;
                }
                else if(elapsed == 30000)
                  OUT_LED1 = 0;
              }
				
				      count_RS485_time++;    //free use for RS485 time
//				      count_CAN_time++;    //free use for CAN time
			}
}





void TIM3_IRQHandler(void)
{
    if ( TIM_GetITStatus(TIM3 , TIM_IT_Update) != RESET ) {
        TIM_ClearITPendingBit(TIM3 , TIM_FLAG_Update);
            do_tim3();
		}
}







///////////////////////////// basic main function:    please don't change any /////////////////////////////

// int main(void)
// {	   		
//    Max_ACKdelay_time = 30000;  //30s Maximum Slave power-on time
//    all_config(); 
//	 
//	  IWDG_Init(64, 1250);  //When you are debugging, you need to comment out this watchdog
//			 
//for(;;) {
//	
//    all_run();
//	
//  if(mode_SM == 1)  //1 Slave     2 Master
//	{
//	
//
//	  if(DOWN_UP_LED_flag == 1)     //if push down button, flash LED1
//	  {
//	    OUT_LED1 = 1;
//		 	OUT_LED2 = 0;
//	  }
//	  else if(DOWN_UP_LED_flag == 2)   //if push up button, flash LED2
//	  {
//	    OUT_LED1 = 0;
//		 	OUT_LED2 = 1;
//	  }
//
//
//		if(Slave_Received_ACK_Successfully_flag == 1)    //if Master's sendback normal ACK
//		{
//		  Slave_Poweroff();
//		}
//		
//		else if(Slave_Received_ACK_Successfully_flag == 2)     //if Master's sendback ACK including alarm
//		{
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//		  LED_flash_1s();
//      Slave_Poweroff();	
//		}
//		
//	}
//	
//	
//	else if(mode_SM == 2)  //1 Slave     2 Master
//	{
//		
////  	if(RS485_RX_HMI_value == 0x33)    //just a example  if use this way to get
////			ALC3_warning_flag = 1;   //Activate the alarm. Once the slave receives ACK, will start flashing the combination of lights indicating alarm
//	     
//		
//    ///////////////////////////////////////use for debug
//		if ((DOWN_land0_31 & 0x01) && !(UP_land0_31 & 0x01)) {
// 		   OUT_LED1 = 1;
//		}

//		if ((DOWN_land0_31 & 0x02) && !(UP_land0_31 & 0x02)) {
// 		   OUT_LED2 = 1;
//		}

//		if ((DOWN_land0_31 & 0x04) && !(UP_land0_31 & 0x04)) {
//   		 OUT_LED3 = 1;
//		}

//		if ((DOWN_land0_31 & 0x08) && !(UP_land0_31 & 0x08)) {
//    	 OUT_LED4 = 1;
//		}
//    ///////////////////////////////////////use for debug
//			
//		
//   }
// }
//}


//void TIM2_IRQHandler(void)
//{
//	    if ( TIM_GetITStatus(TIM2 , TIM_IT_Update) != RESET ) {
//        TIM_ClearITPendingBit(TIM2 , TIM_FLAG_Update);
//              do_tim2();
//			}
//}


//void TIM3_IRQHandler(void)
//{
//    if ( TIM_GetITStatus(TIM3 , TIM_IT_Update) != RESET ) {
//        TIM_ClearITPendingBit(TIM3 , TIM_FLAG_Update);
//            do_tim3();
//		}
//}

///////////////////////////// basic main function:    please don't change any /////////////////////////////




