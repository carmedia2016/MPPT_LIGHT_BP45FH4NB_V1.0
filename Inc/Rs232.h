#ifndef __RS232__H
#define __RS232__H

#include "BP45FH4NB.h"

typedef unsigned char u8;
typedef unsigned int  u16;

/* macro define */
#define Rs232Baud 9600 //Baud  Ext:115200   可設定範圍:2400~256000,但是Baud計算結果,不能小於0
#define Rs232_IO	_pdc4
#define	Rs232  		_pd4
#define	Rs232DataInv  0  //訊號準位  0=不反相     1=反相   其它值=反相
#define Fsys 7500000 //Fsys=HIRC/4 Ext:4M=4000000
#define Baud (Fsys/Rs232Baud/4-10) //Baud  115200=8.68uS  38400=26.04uS 

/* func declaration */
void Rs232_Init();
void Rs232Out(char buf);
void Rs232_Send_Str(char *Str,unsigned char Len);
void Rs232_Send_Data(unsigned int Data);



#endif
