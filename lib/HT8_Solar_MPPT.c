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
//***************************** Include **************************************//  
#include "HT8_Solar_MPPT.h"

volatile Type_MPPT_PNO HT8_v_MPPT_PNO;

volatile unsigned char gv8u_BATI_min_Debounce;
volatile unsigned char gv8u_OV_OC_Debounce;

volatile unsigned char gv8u_P_and_O_Debounce;
#define  gv8u_DeltaI_Debounce gv8u_P_and_O_Debounce

volatile signed  int     gv16_Delta_BAT_I;
#define gv16_Delta_duty	 	gv16_Delta_BAT_I
#define gv16_PV_V_min		gv16_Delta_BAT_I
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
unsigned char  Fun_MPPT_PNO_F_FUNC(unsigned char Chgmode)
{	
	if(Chgmode != 0)
	{
		gv16_PV_V_min = HT8_v_MPPT_PNO.Bat_V + (HT8_v_MPPT_PNO.Bat_V>>2);
		if(HT8_v_MPPT_PNO.pv_V > MPPT_PV_V_min && HT8_v_MPPT_PNO.pv_V > gv16_PV_V_min) //PV Less than min value 
		{	
			if(HT8_v_MPPT_PNO.Mppt_process > 1) //BAT I min check
			{	
				if(HT8_v_MPPT_PNO.Bat_I < MPPT_CHG_BATI_Min)	//BAT I Less than min value 
				{
					gv8u_BATI_min_Debounce ++;
					if(gv8u_BATI_min_Debounce > 20)
					{
						HT8_v_MPPT_PNO.Mppt_process = 0;
						return 0;//error
					}
				}
				else gv8u_BATI_min_Debounce = 0;
				
				if(HT8_v_MPPT_PNO.BAT_I_Prev > 0 && gv16_Delta_BAT_I == 0)
				{
					gv8u_BATI_min_Debounce ++;
					if(gv8u_BATI_min_Debounce > 10)
					{
						HT8_v_MPPT_PNO.Mppt_process = 0x00;
						return 0x00; //error
					}
				}		
			}
			gv16_Delta_BAT_I = (signed int)(HT8_v_MPPT_PNO.Bat_I) - (signed int)(HT8_v_MPPT_PNO.BAT_I_Prev);//										
			switch(HT8_v_MPPT_PNO.Mppt_process)
			{
				case 0x00:
				{
					if(HT8_v_MPPT_PNO.Bat_V < HT8_v_MPPT_PNO.pv_V && HT8_v_MPPT_PNO.pv_V != 0)
					{
						HT8_v_MPPT_PNO.Duty = ((unsigned long)MPPT_Duty_sum * HT8_v_MPPT_PNO.Bat_V) / HT8_v_MPPT_PNO.pv_V; //
						HT8_v_MPPT_PNO.Mppt_process = 0x01;
						return 0x01; //enable
					}				
					return 0x00; //error
				}
				case 0x01:
				{
					HT8_v_MPPT_PNO.BAT_I_max_Duty = HT8_v_MPPT_PNO.Duty;				//
					HT8_v_MPPT_PNO.Duty = HT8_v_MPPT_PNO.Duty + HT8_v_MPPT_PNO.Dutysize; 
					HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;								
					HT8_v_MPPT_PNO.Mppt_process = 0x02;
					//clear buf
					gv8u_BATI_min_Debounce = 0;
					gv8u_OV_OC_Debounce = 0;
					gv8u_P_and_O_Debounce = 0;
					gv8u_DeltaI_Debounce = 0;
					return 0x01; //enable				
				}
				case 0x02://Check Max Mode
				case 0x82:////BAT OCP or OVP Mode
				case 0x92://Max value0 Mode
				case 0xc2://Max value1 Mode 
				case 0xe2://P&O Duty Mode
				{																			
					if(HT8_v_MPPT_PNO.Bat_I > HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max || HT8_v_MPPT_PNO.Bat_V > MPPT_CHG_BATV_Max /*|| HT8_v_MPPT_PNO.Mppt_process == 0x82*/)//ÅÐ”àÊÇ·ñ³¬ß^³äëŠëŠÁ÷»ò³äëŠëŠ‰ºé“??
					{
					//	if(HT8_v_MPPT_PNO.Mppt_process == 0x82)//BAT OCP or OVP
						{
							/*if(HT8_v_MPPT_PNO.Bat_I < MPPT_CHG_BATI_MaxAdjust && HT8_v_MPPT_PNO.Bat_V < MPPT_CHG_BATV_MaxAdjust)//*/
	/*						if(HT8_v_MPPT_PNO.Bat_I < MPPT_CHG_BATI_MaxAdjust && HT8_v_MPPT_PNO.Bat_V < MPPT_CHG_BATV_Max)//
							{
								gv8u_OV_OC_Debounce ++;
								if(gv8u_OV_OC_Debounce >= 10)
								{
									gv8u_OV_OC_Debounce = 0;
									HT8_v_MPPT_PNO.Mppt_process = 0x02;
									HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;		
									HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;											
								}								
							}*/
//							else
//							{
//								if(gv16_Delta_BAT_I > (HT8_v_MPPT_PNO.MPPT_CHG_DeltaBat_Imin<<1))//Check duty Change direction
//								{
//									HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;			//save Prev BAT I
//									HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;	//Duty
//								}										
//								HT8_v_MPPT_PNO.Duty += HT8_v_MPPT_PNO.Dutysize;
//								if(HT8_v_MPPT_PNO.Duty >= MPPT_Duty_max || HT8_v_MPPT_PNO.Duty <= MPPT_Duty_min)
//								{
//									return 0x80;//Bat  ocp or ovp
//								}											
//							}
						}
						//else
						{
							gv8u_OV_OC_Debounce ++;
							if(gv8u_OV_OC_Debounce >= 10)//
							{
								gv8u_OV_OC_Debounce = 11;
								HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;
								if(HT8_v_MPPT_PNO.Dutysize>0)
									HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;//Duty
								HT8_v_MPPT_PNO.Duty += HT8_v_MPPT_PNO.Dutysize;
								HT8_v_MPPT_PNO.Mppt_process = 0x82;
								if(HT8_v_MPPT_PNO.Duty >= MPPT_Duty_max || HT8_v_MPPT_PNO.Duty <= MPPT_Duty_min)
								{
									return 0x80;//Bat  ocp or ovp
								}	
							}
						}																							
					}
					else
					{						
						//gv8u_OV_OC_Debounce = 0;	
						
						if(HT8_v_MPPT_PNO.Mppt_process == 0x82)
						{
							if(HT8_v_MPPT_PNO.Bat_I < MPPT_CHG_BATI_MaxAdjust && HT8_v_MPPT_PNO.Bat_V < MPPT_CHG_BATV_MaxAdjust)//
							{
								gv8u_OV_OC_Debounce --;
								if(gv8u_OV_OC_Debounce < 1)
								{
									gv8u_OV_OC_Debounce = 0;
									HT8_v_MPPT_PNO.Mppt_process = 0x02;
									HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;		
									HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;											
								}								
							}						
						}
						
						else
						{				
							if(HT8_v_MPPT_PNO.Mppt_process == 0xe2)//P&O DUTY Mode
							{						
								HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;			//save Prev BAT I	
								gv8u_P_and_O_Debounce ++;
								if(gv8u_P_and_O_Debounce >= MPPT_PNO_Time)
								{
									gv8u_P_and_O_Debounce = 0;
									HT8_v_MPPT_PNO.Mppt_process = 0x01;
								}
								return 0x01;																
							}
							else
							{
								if(HT8_v_MPPT_PNO.Mppt_process == 0xc2)
								{
									gv8u_DeltaI_Debounce = 0;
									HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;	//save Prev BAT I
									gv16_Delta_duty = HT8_v_MPPT_PNO.BAT_I_max_Duty - HT8_v_MPPT_PNO.Duty;
									if(gv16_Delta_duty < 0)gv16_Delta_duty = 0 - gv16_Delta_duty;
									if(HT8_v_MPPT_PNO.Dutysize < 0)	
									{
										if(gv16_Delta_duty <= (0 - HT8_v_MPPT_PNO.Dutysize))
										{
											HT8_v_MPPT_PNO.Duty = HT8_v_MPPT_PNO.BAT_I_max_Duty;
											HT8_v_MPPT_PNO.Mppt_process = 0xe2;
											gv8u_P_and_O_Debounce = 0;
											return 0x01;
										}
									}
									else
									{
										if(gv16_Delta_duty <= HT8_v_MPPT_PNO.Dutysize)
										{
											HT8_v_MPPT_PNO.Duty = HT8_v_MPPT_PNO.BAT_I_max_Duty;
											HT8_v_MPPT_PNO.Mppt_process = 0xe2;
											gv8u_P_and_O_Debounce = 0;
											return 0x01;
										}
									}											
								}
								else
								{
									if(gv16_Delta_BAT_I >= (HT8_v_MPPT_PNO.MPPT_CHG_DeltaBat_Imin>>1))
									{
										gv8u_DeltaI_Debounce = 0;	
										if(HT8_v_MPPT_PNO.Mppt_process == 0x92)
										{
											HT8_v_MPPT_PNO.BAT_I_max_Duty = HT8_v_MPPT_PNO.Duty;
											HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;	//save max BAT I
										}
										else if(gv16_Delta_BAT_I > HT8_v_MPPT_PNO.MPPT_CHG_DeltaBat_Imin)
										{								
											HT8_v_MPPT_PNO.Mppt_process = 0x92;
											HT8_v_MPPT_PNO.BAT_I_max_Duty = HT8_v_MPPT_PNO.Duty;
											HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;	//save max BAT I
										}																			
									}
									else if(gv16_Delta_BAT_I < (0 - (HT8_v_MPPT_PNO.MPPT_CHG_DeltaBat_Imin)))
									{
										gv8u_DeltaI_Debounce ++;
										if(gv8u_DeltaI_Debounce >= 5)
										{
											gv8u_DeltaI_Debounce = 0;
											HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;	//save prev BAT I
											HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;//Duty
											if(HT8_v_MPPT_PNO.Mppt_process == 0x92)
											{											
												HT8_v_MPPT_PNO.Mppt_process = 0xc2;
												if(HT8_v_MPPT_PNO.BAT_I_max_Duty > HT8_v_MPPT_PNO.Duty)
												{
													if(HT8_v_MPPT_PNO.Dutysize < 0)HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;
												}
												else if(HT8_v_MPPT_PNO.BAT_I_max_Duty < HT8_v_MPPT_PNO.Duty)
												{
													if(HT8_v_MPPT_PNO.Dutysize > 0)HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;
												}
												else
												{
													HT8_v_MPPT_PNO.Mppt_process = 0xe2;
													gv8u_P_and_O_Debounce = 0;											
												}
												return 0x01;
											}									 
										}
										else if(gv8u_DeltaI_Debounce > 1)
										{
											return 0x01;
										}
									}
									else
									{
										gv8u_DeltaI_Debounce = 0;
									}															
								}					
							}						
							HT8_v_MPPT_PNO.Duty = HT8_v_MPPT_PNO.Duty + HT8_v_MPPT_PNO.Dutysize; 						
							if(HT8_v_MPPT_PNO.Duty >= MPPT_Duty_max) 
							{
								HT8_v_MPPT_PNO.Duty = MPPT_Duty_max;
								HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;	//save prev BAT I
								if(HT8_v_MPPT_PNO.Dutysize > 0)HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;
							}
							else if(HT8_v_MPPT_PNO.Duty <= MPPT_Duty_min)
							{														
								HT8_v_MPPT_PNO.Duty = MPPT_Duty_min;
								HT8_v_MPPT_PNO.BAT_I_Prev = HT8_v_MPPT_PNO.Bat_I;	//save prev BAT I
								if(HT8_v_MPPT_PNO.Dutysize < 0)HT8_v_MPPT_PNO.Dutysize = 0 - HT8_v_MPPT_PNO.Dutysize;
							}
						}									
					}										
					return 1;
				}
				default:break;
			}
		}
	}
	HT8_v_MPPT_PNO.Mppt_process = 0;
	return 0;
}
