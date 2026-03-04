/********************************************************************************
  * @file Solar_MPPT.h
  * @author Holtek Semiconductor Inc.
  * @version V1.0.0
  * @date 2021-05-14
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
//*************************** Structure Definition ******************************//
typedef struct {
	volatile unsigned int    pv_V;						//R/W:PV voltage 	unit:10mV
	volatile unsigned int    Bat_V;						//R/W:BAT voltage	unit:10mV			
	volatile unsigned int    Bat_I;						//R/W:BAT current	unit:10mA
	
	volatile unsigned char   Duty;						//only Read:Duty  													unit:- 
  	volatile signed   char   Dutysize;					//R/W:Dutysize														unit:- 		
	volatile unsigned char   BAT_I_max_Duty;			//only Read:BAT I max Duty 											unit:-
	
	volatile unsigned int    BAT_I_Prev;				//only Read:BAT current prev										unit:10mA	
	volatile unsigned int    MPPT_CHG_BATI_Max;			//R/W:Charge BAT current max										unit:10mA
	volatile unsigned char   MPPT_CHG_DeltaBat_Imin;	//R/W:Charge BAT current Minimum variation of current difference	unit:10mA
	
	volatile unsigned char   Mppt_process;  			//MPPT process														unit:-	
} Type_MPPT_PNO;
//******************************* Variable Definition ***************************//
extern volatile Type_MPPT_PNO HT8_v_MPPT_PNO;
__attribute__((at(0x1B0))) static volatile unsigned char   MPPT_Duty_sum;			//R/W:Duty Total series							unit:-		
__attribute__((at(0x1B1))) static volatile unsigned char   MPPT_Duty_min;			//R/W:Duty min									unit:-		
__attribute__((at(0x1B2))) static volatile unsigned char   MPPT_Duty_max;			//R/W:Duty max									unit:-

__attribute__((at(0x1B3))) static volatile unsigned int    MPPT_CHG_BATV_Max;		//R/W:Charge BAT Voltage max 					unit:10mV													
__attribute__((at(0x1B5))) static volatile unsigned int    MPPT_CHG_BATV_MaxAdjust;	//R/W:Charge BAT Voltage max Adjustment value	unit:10mV
	
__attribute__((at(0x1B7))) static volatile unsigned char   MPPT_CHG_BATI_Min;		//R/W:Charge BAT current min					unit:10mA		
__attribute__((at(0x1B8))) static volatile unsigned int    MPPT_CHG_BATI_MaxAdjust;	//R/W:Charge BAT current max Adjustment value	unit:10mA

__attribute__((at(0x1BA))) static volatile unsigned int    MPPT_PV_V_min;			//R/W:Solar panels Voltage min					unit:10mV
	
__attribute__((at(0x1BC))) static volatile unsigned char   MPPT_PNO_Time;			//R/W:Retrace time 								unit:Function call cycle	

/******************************************************************************
* Structure  Function Definition
Type_MPPT_PNO		
* Input : 
		u16  pv_V;				//PV voltage			
		u16  Bat_I;				//BAT current
		u16  Bat_V;				//BAT voltage
	Chgmode:
		0:disable 
		1:enable
* output :
 	u8   Duty value;
	ControlStatus:
		0x01:enable , Duty value Effective 
		0x00:error  , close Charge
		0x80:error BAT I OCP  or BAT V OVP , close Charge	
******************************************************************************/
unsigned char  Fun_MPPT_PNO_F_FUNC(unsigned char Chgmode);
/******************************************************************************
* Example:
*	Initialization & Library Configuration example	
* 	The parameters are configured during initialization or start-up of charging
******************************************************************************/
//void fun_HT8_mppt_chg_Config(void)
//{
//	MPPT_Duty_sum = 200;						//Duty Total series
//	MPPT_Duty_min = 20;							//Duty min
//	MPPT_Duty_max = 190;						//Duty max
//	HT8_v_MPPT_PNO.Dutysize = 1;
//	
//	MPPT_CHG_BATV_MaxAdjust = 357;				//3.57
//	MPPT_CHG_BATV_Max = 360;					//3.60V
//	
//	MPPT_CHG_BATI_Min = 10;						//100mA
//	HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max = 600; 	//6A
//	MPPT_CHG_BATI_MaxAdjust = 580;				//5.8A
//	HT8_v_MPPT_PNO.MPPT_CHG_DeltaBat_Imin = 6;	//60mA
//	
//	MPPT_PV_V_min = 300;						//PV min 3V
//	
//	MPPT_PNO_Time = 100;						//100*100ms  = 10s
//	
//	HT8_v_MPPT_PNO.Mppt_process = 0;
//} 

#endif
