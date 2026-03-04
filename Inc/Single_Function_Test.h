#ifndef __SingleFuncTest__
#define __SingleFuncTest__
#include "BP45FH4NB.h"
#include "define.h"

/* macro define */
/* key 1 */
#define  	key1c		_pbc4
#define  	key1   	 	_pb4
#define  	key1_ph		_pbpu4
/* key 2 */
#define  	key2c		_pbc5
#define  	key2   	 	_pb5
#define  	key2_ph		_pbpu5
/* key value */
#define  	key1_press		1
#define  	key2_press 		2
#define		key_no_press	0

/* func declaration */
void key_init(void);
void key_reset(void);
u8 key_func(void);

void Segment_Function_Test(u16 data);
void Buck_Pwm_Test(void);
void ADC_Test(u8 channel);

void Uart_Init();
void Uart_Send_Data();


#endif
