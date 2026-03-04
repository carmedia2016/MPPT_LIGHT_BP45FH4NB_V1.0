#include "Rs232.h"

/**
  * @brief ：						--uart init
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void Rs232_Init()
{
	_pds1 = 0x00;
	Rs232_IO = 0;
	Rs232 = 1;
}

/**
  * @brief ：						--uart send byte
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void Rs232Out(char buf)
{
    char i;	
//PC3 Output rs232 start+buf0~7+stop bit  ,bit:0=12V   1=-12V
//baud=115200  =8.68us/bit 
//baud=9600   =104.17uS/bit
//Rs232Baud (5000000/115200-10) //Baud  =115200   2400~256000
//傳送RS232訊號,必需先暫停中斷發生,
/*    _emi=0;*/
    if (Rs232DataInv==0)Rs232=0; else Rs232=1;
    GCC_DELAY(Baud);
   //計算Rs232Baud時有預減12(For迴圈的clk數,這裡需補上)
    GCC_DELAY(27);	//5V trim 30MHz
    //GCC_DELAY(11);
    for (i=0;i<8;i++)
    {
//RS232訊號和數位訊號反相  0=+12V  1=-12V
        if ((buf&1)==0) 
            {
                //if (Rs232DataInv==0)Rs232=0; else Rs232=1;
                Rs232=0;
            }
            else 
            {
                //if (Rs232DataInv==0)Rs232=1; else Rs232=0;
                Rs232=1;
            	GCC_NOP();
            }
        buf=buf>>1;
        GCC_DELAY(Baud);
    }
     if (Rs232DataInv==0)Rs232=1; else Rs232=0;
    GCC_DELAY(Baud);
    //計算Rs232Baud時有預減12(For迴圈的clk數,這裡需補上)
    GCC_DELAY(27);
    //GCC_DELAY(11);
    //恢復中斷
/*    _emi=1;*/
    //兩個字元間間隔2 CLK
    GCC_DELAY(2);
}

/**
  * @brief ：						--uart send string
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void Rs232_Send_Str(char *Str,u8 Len)
{
	u8 i;
	_emi = 0;
	Rs232_Init();
	for(i=0;i<Len;i++)
	{
		Rs232Out(*Str);
		Str ++;
	}
	_emi = 1;
}

/**
  * @brief ：						--uart send data
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void Rs232_Send_Data(unsigned int Data)
{
	char hundred,tens,unit,thousand,i;
	_emi = 0;
	Rs232_Init();
	thousand = Data/1000 + 0x30;	
	hundred  = Data%1000/100 + 0x30;
	tens = Data%1000%100/10 + 0x30;
	unit = Data%1000%100%10 + 0x30;			
	for(i=0;i<4;i++)
	{
		switch(i)
		{
			case 0: Rs232Out(thousand);break;
			case 1: Rs232Out(hundred);break;
			case 2: Rs232Out(tens);break;
			case 3: Rs232Out(unit);break;
		}
	}
	_emi = 1;
}
