#ifndef __LED_H
#define __LED_H	 
#include "sys.h"


void LED_Init(void);



#define  OUT_LED4   PBout(13)
#define  OUT_LED3   PBout(14)
#define  OUT_LED2   PBout(15)
#define  OUT_LED1   PAout(8)

#define  OUT_power   PBout(4)

#define  OUT_M0   PBout(3)
#define  OUT_M1   PAout(15)

#define  IN_Button_Up     PBin(5)
#define  IN_Button_Down   PBin(6)
#define  IN_Pow_24        PBin(7)


#define  IN_IC1_1_pin   PBin(0)
#define  IN_IC1_2_pin   PAin(6)
#define  IN_IC1_4_pin   PAin(7)
#define  IN_IC1_8_pin   PBin(1)

#define  IN_IC2_1_pin   PBin(2)
#define  IN_IC2_2_pin   PBin(11)
#define  IN_IC2_4_pin   PBin(10)
#define  IN_IC2_8_pin   PBin(12)

#define  PA4   PAout(4)
#define  PA5   PAout(5)


#endif
