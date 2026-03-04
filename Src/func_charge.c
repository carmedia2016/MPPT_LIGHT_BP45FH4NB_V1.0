#include "BP45FH4NB.h"
#include "variable.h"
#include "HT8_Solar_MPPT.h"
#include "define.h"
#include "Rs232.h"

/**
  * @brief �?					--charge initial.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_charge_init()
{
	PIR_Scan_on_off = 0;										//disable pir function
	load_PWM_on_off = 0;
	IO_MODE;
	PWM_NMOS_ENC =0;
	PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
	f_pir_timeout=0;				
	BAT_Count=0;
	//_tmpc0=0b10110000;		
	/* 互補輸出配置順序 ocvpc �?pbs0 �?cpr ,改變順序則AX和CX輸出相同電平 */
	//_ocvpc  = 0b00001111;	//ocp,ovp on 	
	_ocvpc  = 0b00001100;	//ocp,ovp off,config buck pwm pins output state
	_cpr    = 0b11100110;	//prescaler on,fd = fh, PWMH = C,PWML = D
	_ptmal=HT8_v_MPPT_PNO.Duty;
	_ptmah=HT8_v_MPPT_PNO.Duty>>8;	
	_ptmrpl = MPPT_Duty_sum;
	_ptmrph = MPPT_Duty_sum >> 8;			//Buck pwm freq = 150KHz
	_emi=0;	
	_emi=1;	  	
	offset_pv_isen=ADC10Data(channel_pv_isen);	
    ocp_setting(positive_phase);
	ad_bat_isen=ADC10Data(channel_bat_isen);
	offset_bat_isen=ad_bat_isen;      		
}

/**
  * @brief �?					--MPPT CHARGE INITIAL
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void fun_HT8_mppt_chg_Config(void)
{
	MPPT_Duty_sum = pwm_Duty_sum;						//Duty Total series PWM占空�??，由MCU寄存器限定，�?
	MPPT_Duty_min = pwm_Duty_min;						//Duty min			PWM占空比下限，由MCU寄存器限定，�?
	MPPT_Duty_max = pwm_Duty_max;						//Duty max			PWM占空比上限，由MCU寄存器限定，�?
	HT8_v_MPPT_PNO.Dutysize = pwm_Dutysize;								//					�?�?，影?�?速度�?�?�?
	MPPT_PNO_Time = pwm_PNO_Time;						//100*100ms  = 10s	�?周期，影?�?效率和跟?速度
	
	MPPT_CHG_BATV_MaxAdjust = bat_CHG_BATV_MaxAdjust;	//3.57				?池最大充????�??�?�??
	MPPT_CHG_BATV_Max = bat_CHG_BATV_Max;				//3.65V				?池最大充???，充?截止??
	
	MPPT_CHG_BATI_Min = bat_CHG_BATI_Min;				//100mA				最小充??流，小于?值停止充?�?
	HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max = bat_CHG_BATI_Max; 				//4A				最大充??�?根据硬件�?流和耗散功率?定上限值，也不得超??池最大充??�?
	MPPT_CHG_BATI_MaxAdjust = bat_CHG_BATI_MaxAdjust;					//3.8A				最大充??�?�?流，建议低于	bat_CHG_BATI_Max 100~200 mA
	HT8_v_MPPT_PNO.MPPT_CHG_DeltaBat_Imin = bat_CHG_DeltaBat_Imin;		//40mA      		?池充??�?流，�?% * bat_CHG_BATI_Max ?�?
			
	MPPT_PV_V_min = PV_V_min;							//PV min 3V 		光伏板最低充???，建?至少�?池截止放???�?.8V而不高于2V，即=V_BAT+0.8 ~ V_BAT+2
	HT8_v_MPPT_PNO.Mppt_process = 0;									//					不能修改no modify 
}    

/**
  * @brief �?					--adjust pwm duty of buck .
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void UP_DUTY()
{
	_ptmal=HT8_v_MPPT_PNO.Duty;
	_ptmah=0;
}


/**
  * @brief �?					--charge process.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_charge()
{	
	switch(charge_phase)
	{
		case charge_init: 
		{		
			fun_HT8_mppt_chg_Config();
			_emi=0;
			if(Fun_MPPT_PNO_F_FUNC(1) == 0) //error,do not process MPPT charge
			{				
				charge_phase = charge_init;
				stop_charge();			  
				break;
			}
			else	//turn on mppt charge
			{								
				func_charge_init();	
				BAT_Step = bat_cc;		
			    charge_phase = charge_bat_detect;	 								//next phase					    
				P_MOS0_ENC=0;
				P_MOS0_EN=1;
			    pnmos_on_off=1;	
				_pbs0   = 0b00000101;	//config pb0,pb1 as buck pwm pins
			    f_charge=1;
			}
			_emi=1;			    
			break;
		}
		case charge_bat_detect:														//battery voltage detect
		{		  		  					  								  		  		  
			if(f_100ms)
			{	
//										_pac0=0;
//						_pa0=~_pa0;
				if(debug==1)		
				Rs232Out(0xaa);	
				f_100ms = 0;				   				  				  			  	  
				switch(BAT_Step)
				{		    					
					case bat_cc:
					{			      		      	  
						if(HT8_v_MPPT_PNO.Bat_V > CHECK_V_CC_CV)  									//Battery Voltage >3.4V
						{	       	 						     
							BAT_Count++;	
							if(BAT_Count >=10)
							{	   
								BAT_Step = bat_cv;									
								BAT_Count  = 0;		 									 		        
							}
						}
						else
						 BAT_Count=0;						  		   
					  break; 
					}
					
					case bat_cv:	
					{	
						/* 此处vbat判断有问题，可能会导致突然停止充电，需要修�?*/      
						if(HT8_v_MPPT_PNO.Bat_V  > CHECK_V_END_CHG)  									//Battery Voltage >3.65V
						{	       	 						     
						    BAT_Count++;	
						    if(BAT_Count >=5)
							{	   
							   BAT_Count  = 0;	  	
							   if(HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max > bat_CHG_BATI_Min)
							   {	
							  	 HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max -= 10 ;		//cc值减�?00mA
							  	 MPPT_CHG_BATI_MaxAdjust -= 10;
							   }
							   else
							   {
						       	f_charge_FULL = 1;					
						       	charge_phase  = charge_complete;		 			//Charge complete mode					
							   	pnmos_on_off  = 0;									//BOOST PWM	OFF
							   	P_MOS_ENC=0;
							   	N_MOS_ENC=0;
							   	P_MOS_EN   = 1;
							   	N_MOS_EN   = 1;
							   	_pbs0	= 0b00000000;								//PB3,PB4 as normal I/O function
							   	return;	 		        
							   }						    
							}
						}
						else
						  	BAT_Count=0;
						 break;	
					}				               
				}
				_emi=0;				
				charge_phase = 	Fun_MPPT_PNO_F_FUNC(1);	
				_emi=1;
				if(charge_phase == 0 || (charge_phase == 0x80 && HT8_v_MPPT_PNO.Bat_I > HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max)) //error,do not process MPPT charge
				{
					if(debug==1)
					Rs232Out(0xcc);
					charge_phase = charge_init;		
					stop_charge();			  
				}
				else 
				{
					charge_phase = charge_bat_detect;
					UP_DUTY(); 
				}									  
			}	  
			break;	
		}							
		case charge_complete: 
		{
			if(f_100ms)
			{
				f_100ms=0;	
				if(HT8_v_MPPT_PNO.Bat_V  < CHECK_V_ReCHG)
				{
					charge_phase=charge_init;
					BAT_Step=bat_scc;
					BAT_Count=0;
				}
			}			  
			break;	
		}						
	}
}	
