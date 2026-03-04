#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"
#include "HT8_Solar_MPPT.h"
#include "Rs232.h"

/**
  * @brief ：						--key scan .
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_keyscan()
{
	key1_ioc=1;
	key2_ioc=1;
	key1_iopull=1;
	key2_iopull=1;	
	GCC_DELAY(10);
	if(key1==0 && key2==0)
		;
	else
	{
		if(key1==0 && f_wait_1s==0)
		{
			GCC_DELAY(100);
			if(key1==0)
			{	
				if(debug==1)		
				Rs232Out(0x44);	
						
				cnt_4s=0;
				f_wait_1s=1;
				cnt_1s=0;
				mutexKeyOrIr = keySettingMode;
//				if(f_setting_mode==0)
//				{
//					f_setting_mode=1;				
//					return	;
//				}		
				f_pir_timeout=0;			
//				load_PWM_on_off = 0;
//				IO_MODE;
//				PWM_NMOS_ENC =0;
//				PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
				PIR_Scan_on_off=0;
				cnt_pir_15s=0;
				BAT_Step=0;
				BAT_Count=0;								

				f_power_off=0;
				f_simulation_mode=1;
				f_work_mode=0;											
				flag_charge._Byte=0;				
				flag_workstage._Byte=0;	
				stop_work();
				//stop_charge();							
				//f_mppt_charge=1;
								
//				key1_mode++;
//				if(key1_mode>2)
//					key1_mode=1;
//				if(key1_mode==1)
//				{
//					key2_func=1;				
//					f_work_mode=1;
//					PIR_Scan_on_off=1;		
//					f_pir_mode=1;
					key1_mode=1;
					stop_charge();					
					f_always_on=0;
					//flag_charge._Byte=0;
					f_mppt_charge=1;		//mppt charge mode
//				}
//				if(key1_mode==2)
//				{				
////					key2_func=0;
////					f_simulation_mode=1;
////					f_charge_discharge=1;
////					f_always_on=1;
////					stop_work();
//					key2_func = 0;
//					stop_charge();
//					f_always_on=0;
//					flag_charge._Byte=0;
//					f_direct_charge=1;		//schottky/diode charge directly 
//				}
				if(f_setting_mode==0)
				{
					f_setting_mode=1;				
					//return;
				}			
			}				
		}
		if(key2==0 && f_wait_1s==0)
		{
			if(debug==1)		
			Rs232Out(0x55);	
			
			cnt_4s=0;
			f_wait_1s=1;
			cnt_1s=0;
			mutexKeyOrIr = keySettingMode;
			f_pir_timeout=0;
			PIR_Scan_on_off=0;
			cnt_pir_15s=0;
			BAT_Step=0;
			BAT_Count=0;								

			f_power_off=0;
			f_simulation_mode=1;
			f_work_mode=0;											
			flag_charge._Byte=0;				
			flag_workstage._Byte=0;	
			stop_work();
			
			key1_mode = 2;
			stop_charge();
			f_always_on=0;
			//flag_charge._Byte=0;
			f_direct_charge=1;		//schottky/diode charge directly 
				
			if(f_setting_mode==0)
			{
				f_setting_mode=1;				
				//return	;
			}						
		}
		
//		{
//			GCC_DELAY(100);
//			if(key2==0)
//			{	
//				f_pir_timeout=0;			
//				load_PWM_on_off = 0;
//				IO_MODE;
//				PWM_NMOS_ENC =0;
//				PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
//				PIR_Scan_on_off=0;
//				cnt_pir_15s=0;
//				BAT_Step=0;
//				BAT_Count=0;								
//				cnt_4s=0;
//				f_wait_1s=1;
//				cnt_1s=0;	
//				if(f_setting_mode==0)
//				{
//					f_setting_mode=1;
//					return ;
//				}				
//				if(f_work_mode==1)
//				{		
//					f_power_off=0;
//					stop_work();
//					key2_func++;
//					if(key2_func>6)
//						key2_func=1;
//					flag_workstage._Byte=0;	
//					switch(key2_func)
//					{
//						case 1: {
//									f_pir_mode=1;
//									PIR_Scan_on_off=1;
//									break;
//								}
//						case 2: f_timing1_mode=1;
//								break;
//						case 3: f_timing2_mode=1;
//								break;
//						case 4: f_timing3_mode=1;
//								break;
//						case 5:	f_always_on=1;
//								break;	
//						case 6:	{
//									stop_work();
//									f_power_off=1;
//									display;
//									DIG1_EN=1;
//									DIG2_EN=1;
//									DIG3_EN=1;																	
//									break;	
//								}	
//						default:	
//								break;							
//					}	
//				}
//				else if(f_simulation_mode==1)
//				{
////					stop_charge();
////					f_always_on=0;
////					flag_charge._Byte=0;
//					key2_func++;
//					if(key2_func>2)							//charge and discharge together
//					{
//						key2_func=0;
//						f_charge_discharge=1;
//						f_always_on=1;
//						f_mppt_charge=1;
//					}
//					if(key2_func==1)
//					{		
//						f_direct_charge=1;					//schottky/diode charge directly
//					}
//					if(key2_func==2)
//					{			
//						f_mppt_charge=1;					//mppt charge
//					}										
//				}	
//			}				
//		}			
	}
	key1_ioc=0;
	key2_ioc=0;
	key1_iopull=0;
	key2_iopull=0;
}

