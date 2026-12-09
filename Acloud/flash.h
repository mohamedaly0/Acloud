#ifndef __FLASH_H
#define	__FLASH_H

#include "stm32f10x.h"



#define WRITE_START_ADDR  ((uint32_t)0x08008000)
#define WRITE_END_ADDR    ((uint32_t)0x08008400)



typedef enum 
{ 
  FAILED = 0, 
  PASSED = !FAILED
} TestStatus;

int InternalFlash_Test(void);


int ReadAFromFlash(uint16_t* pA);
int ReadBFromFlash(uint16_t* pB);
int ReadCFromFlash(uint16_t* pC); 
int WriteAToFlash(uint16_t A);
int WriteBToFlash(uint16_t B);
int WriteCToFlash(uint16_t C); 


#endif /* __FLASH_H */

