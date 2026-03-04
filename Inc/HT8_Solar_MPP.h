/********************************************************************************
  * @file Solar_MPPT.h
  * @author Holtek Semiconductor Inc.
  * @version V1.0.0
  * @date 2020-08-10
  ******************************************************************************
  * @attention
  *
  * Firmware Disclaimer Information
  *
  * 1. The customer hereby acknowledges and agrees that the program technical documentation, including the
  *    code, which is supplied by Holtek Semiconductor Inc., (hereinafter referred to as "HOLTEK") is the
  *    proprietary and confidential intellectual property of HOLTEK, and is protected by copyright law and
  *    other intellectual property laws.
  *
  * 2. The customer hereby acknowledges and agrees that the program technical documentation, including the
  *    code, is confidential information belonging to HOLTEK, and must not be disclosed to any third parties
  *    other than HOLTEK and the customer.
  *
  * 3. The program technical documentation, including the code, is provided "as is" and for customer reference
  *    only. After delivery by HOLTEK, the customer shall use the program technical documentation, including
  *    the code, at their own risk. HOLTEK disclaims any expressed, implied or statutory warranties, including
  *    the warranties of merchantability, satisfactory quality and fitness for a particular purpose.
  *
  * <h2><center>Copyright (C) Holtek Semiconductor Inc. All rights reserved</center></h2>
  ************************************************************************************************************/
#ifndef _HT8_Solar_MPPT_h_
#define _HT8_Solar_MPPT_h_

//*********** Structure Definition ********//

typedef struct {
	volatile unsigned int    pv_I;				//PV current
	volatile unsigned int    pv_V;				//PV voltage			
	volatile unsigned int    Bat_I;				//BAT current
	volatile unsigned int    Bat_V;				//BAT voltage
	volatile unsigned int  	 Bat_max_I;			//BAT CHG max current
	volatile unsigned char   DeltaBat_Imin;		//BAT Delta min current
	volatile unsigned char   Duty;				//Duty 
	volatile unsigned char   PowermaxDuty;		//Duty max
  	volatile signed   char   Dutysize;			//Dutysize
	volatile unsigned char   DeltaPowermin;		//PV power Delta min
	volatile unsigned int    PanelPower_Prev;	//PV power prev
	volatile unsigned char   Mppt_process;  	//MPPT process    adValue   
	volatile unsigned char   Mppt_debounce;		//Mppt Debounce	
}Type_MPPT_PNO;

//*********** Macro    Definition ********//
#define MPPT_Duty_sum				200		//Duty Total series
#define MPPT_Duty_min				20		//Duty min•×
#define MPPT_Duty_max				190		//Duty max
#define MPPT_CHG_BATVMaxRipple		355		//3.55V
#define MPPT_CHG_BATVMax			360		//3.60V
#define MPPT_PV_I_min				0		//10mA
#define MPPT_PV_V_min				300		//3V
#define MPPT_PNO_Time				100		//10*100ms  = 1s
#define CNT_BAT						4		//Number of cells in parallel

//*********** Function Definition ********//
void Fun_MPPT_PNO_F_init(void);
unsigned char  Fun_MPPT_PNO_F_FUNC(unsigned char Chgmode);

//*********** Variable Definition ********//
extern volatile Type_MPPT_PNO gv_MPPT_PNO;
extern volatile unsigned int gv16u_PanelPower;
extern volatile signed   int  gv16_DeltaP;  


#endif
