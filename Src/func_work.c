#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"
#include "HT8_Solar_MPPT.h"


/**
  * @brief ：						--operate according to different modes.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_work()
{
	if(f_1s_pir)
	{
		f_1s_pir=0;
		if(f_timing1_mode==1 ||f_timing2_mode==1 ||f_timing3_mode==1)
		{
			if(f_pir_timeout==0)
			{
				BAT_Step++;	
				if(BAT_Step>=5)
				{
					BAT_Step=0;
					if(BAT_Count<12)
						BAT_Count++;
					if(f_timing1_mode)
					{
						if(BAT_Count>=2)
						{
							f_pir_timeout=1;	
						}
					}
					else if(f_timing2_mode)
					{
						if(BAT_Count>=3)
						{
							f_pir_timeout=1;	
						}						
					}
					else
					{
						if(BAT_Count>=4)
						{
							f_pir_timeout=1;	
						}						
					}
				}
				if(f_pir_timeout)
				{
					BAT_Count=0;
					load_PWM_on_off = 0;
					IO_MODE;
					PWM_NMOS_ENC =0;
					PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
					PIR_Scan_on_off = 1;				
				}				
			}
		}
		if(cnt_pir_15s!=0)
			cnt_pir_15s--;			
	}							
	if(f_power_off)														//OFF
	{
		;
	}	
	if(f_pir_mode==1 || f_pir_timeout==1)								//PIR
	{
		PIR_Scan_on_off = 1;
		pir_mode();
	}
	if(f_timing1_mode || f_timing2_mode || f_timing3_mode)				//2H/4H/6H + PIR
	{
		if(f_pir_timeout==0)
		{
			PWM_MODE;
			load_PWM_on_off = 1;
//			IO_MODE;
//			PWM_NMOS_ENC =0;
//			PWM_NMOS=1;	
		}
	}
	if(f_always_on)														//ON
	{
//		PWM_MODE;
//		load_PWM_on_off = 1;
		IO_MODE;
		PWM_NMOS_ENC =0;
		PWM_NMOS=1;	
	}					
}

