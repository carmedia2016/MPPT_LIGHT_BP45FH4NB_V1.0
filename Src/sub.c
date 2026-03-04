#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"
#include "HT8_Solar_MPPT.h"
#include "Rs232.h"

extern volatile unsigned int gv16u_PV_I;

/**
  * @brief �?					--collect 10 groups ad data and get average from 8 groups
  * @param[in]: 					--u8 channel which can be channel_pv_voltage 
  *															  channel_pv_isen
  * 														  channel_bat_voltage
  *															  channel_bat_isen
  *															  channel_load_isen
  *															  channel_ntc
  * @retval:  						--u16 ADC_Value or ADC_Value/16. 
  */
u16 ADC10Data(u8 channel)
{	
	volatile unsigned char i;
	volatile unsigned int  ADC_Data[3];	
	u16 ADC_Value =0;  
	u16 ret;	
	//_adcen = 1;			//adc使能在正式代碼中在使用前才開啟，一直開啟會增加耗電，正式代碼中本條代碼需要注釋掉
	
	_sadc0=_sadc0 & 0xf0;
	_sadc0=_sadc0 | channel;	
//	GCC_DELAY(20);		//ton2set = 4us = 8 instruction
	_emi=0;	
//	_pac0 = 0;
//	_pa0 = 1;	//toggle
	for(i=0; i<10; i++)				//read 10 adc data
	{	
		_start =0;
		_start =1;
		_start =0;
		while(_adbz);
		ADC_Data[0]=_sadol;
		ADC_Data[0]+=(_sadoh<<8);
//	    asm("mov a, %0" : "=m" (_adrl) );
//	    asm("mov _ADC_Data[0],a");
//	    
//	    asm("mov a, %0" : "=m" (_adrh) );
//	    asm("mov _ADC_Data[1],a");  
	    							  		    	
		ADC_Value += ADC_Data[0];			
		if(i==0)
		{
		  ADC_Data[1] = ADC_Data[0];  
		  ADC_Data[2] = ADC_Data[0];   	  
		}
		else
		{
		  if(ADC_Data[0] < ADC_Data[1]) ADC_Data[1] = ADC_Data[0];   	//min
		  if(ADC_Data[0] > ADC_Data[2]) ADC_Data[2] = ADC_Data[0];   	//max	
		}								
	}
//	_pa0 = 0;		//toggle

	ADC_Value -= ADC_Data[1];
	ADC_Value -= ADC_Data[2];
	ADC_Value  = ADC_Value>>3;											//get average			
	if((channel == channel_pv_voltage) || (channel == channel_bat_voltage) || (channel == channel_ntc))
		ret=ADC_Value;
	else
		//ret=ADC_Value>>4;
		//ret = ADC_Value >> 1;	//10m ohm 採樣電阻，分辨率6mA/ad_ac_value
		ret = ADC_Value >> 2; //10m ohm 採樣電阻，分辨率11mA/ad_value
		//ret = ADC_Value >> 3; //10m ohm 採樣電阻，分辨率23mA/ad_value
		//ret = ADC_Value >> 4; //10m ohm 採樣電阻，分辨率23mA/ad_value		
	_emi=1;	
	return ret;
}

/**
  * @brief �?					--temperature detect, stop charge and turn off light when high temperature
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void ntc_detect()
{
//	_emi=0;
//	DIG1_EN=1,DIG2_EN=1,DIG3_EN=1;										//seg off
//	GCC_DELAY(4000);
	ad_ntc=ADC10Data(channel_ntc);
	if(ad_ntc<29)  														//80�?
	{
		stop_work();
		stop_charge();				
	}
//	DIG1_EN=0,DIG2_EN=0,DIG3_EN=0;										//seg on
//	_emi=1;	
}

/**
  * @brief �?					--Perform different actions according to the ir command.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void ir_process()
{
	if(f_irok==1)
	{	
		f_irok=0;
		if(IRcord[0]==0x80 && IRcord[1]==0x7f)
		{
			if(IRcord[2]==0x01 || IRcord[2]==0x1a || IRcord[2]==0x02 || IRcord[2]==0x12 || IRcord[2]==0x03 || IRcord[2]==0x1e)
			{					
				stop_charge();																			
				f_direct_charge=0;
				f_charge_discharge=0;
				f_mppt_charge=1;
				f_pir_timeout=0;
				load_PWM_on_off = 0;
				IO_MODE;
				PWM_NMOS_ENC =0;
				PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
				PIR_Scan_on_off=0;
				cnt_pir_15s=0;
				BAT_Step=0;
				BAT_Count=0;
												
				f_power_off=0;
				cnt_1s=0;
				cnt_4s=0;
				f_setting_mode=1;
				mutexKeyOrIr = irSettingMode;						
				flag_workstage._Byte=0;
				f_work_mode=1;
				irSubMode = 0;
									
			}

		    if(IRcord[2]==0x12)											//PIR
			{
				PIR_Scan_on_off=1;										// pir signal source
				f_pir_mode=1;
				irMasterMode=3;
			}
			else if(IRcord[2]==0x1a)									//2H +PIR
			{
				f_timing1_mode=1;
				irMasterMode=4;
				_ctm0al = LOAD_PWM_STEP3;
				_ctm0ah = LOAD_PWM_STEP3 >> 8;
			}
			else if(IRcord[2]==0x02)									//4H +PIR	
			{
				f_timing2_mode=1;
				irMasterMode=5;
				_ctm0al = LOAD_PWM_STEP2;
				_ctm0ah = LOAD_PWM_STEP2 >> 8;
			}
			else if(IRcord[2]==0x03)									//6H +PIR
			{
				f_timing3_mode=1;
				irMasterMode=6;
				_ctm0al = LOAD_PWM_STEP1;
				_ctm0ah = LOAD_PWM_STEP1 >> 8;
			}
			else if(IRcord[2]==0x1e)									//ON
			{
				f_always_on=1;
				irMasterMode=7;
				_ctm0al = LOAD_PWM_DUTY_MAX;
				_ctm0ah = LOAD_PWM_DUTY_MAX >> 8;
			}			
			else if(IRcord[2]==0x01)									//OFF
			{
				load_PWM_on_off = 0;
				IO_MODE;
				PWM_NMOS_ENC =0;
				PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
				f_power_off=1;					
				irMasterMode=8;
			}
//			Digital3_display[0].decade=irMasterMode;
//			Digital3_display[0].single=irSubMode;
		}
	}	
	GCC_CLRWDT();
}

/**
  * @brief :						--pir mode process, keep light on 15s when pir occur 
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void pir_mode()
{
	if(f_pir_occur)
	{
		f_pir_occur=0;
		cnt_pir_15s=6;
//		PWM_MODE;
//		load_PWM_on_off = 1;
		IO_MODE;
		PWM_NMOS_ENC = 0;
		PWM_NMOS=1;	
	}
	else
	{
		if(cnt_pir_15s==0)
		{				
			load_PWM_on_off = 0;
			IO_MODE;
			PWM_NMOS_ENC =0;
			PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
		}
	}
}

/**
  * @brief �?					--stop work ,turn off light.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void stop_work()
{
	
	
	load_PWM_on_off = 0;
	IO_MODE;
	PWM_NMOS_ENC =0;
	PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
}

/**
  * @brief �?					--stop charge.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void stop_charge()
{
 	if(debug==1)		
		Rs232Out(0x33);	
//											_pac0=0;
//						_pa0=~_pa0;	
	pnmos_on_off  = 0;													//BOOST PWM	turn off
	P_MOS0_EN=0;														//turn off PV+ switch
	P_MOS_ENC=0;														 
	N_MOS_ENC=0;
	P_MOS_EN   = 1;
	N_MOS_EN   = 1;
	//_tmpc0	 = 0b00000000;											//PB3,PB4 Normal I/O function
	_pbs0 = 0b00000000;													//PB0,PB1 Normal I/O function
	charge_phase=charge_init;	
	f_charge=0;	
	debounce_pv_vol=0;
	bat_I_lowdebouce=0;
	f_wait_1s=1;
	cnt_1s=0;	 	  
	PIR_Scan_on_off=1; 															//
	ocp_setting(negative_phase);
}

/**
  * @brief �?					--charge and discharge process control .
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void charge_or_discharge()
{
//	f_bat_vol_ok=1; //DEBUG
//	f_pv_vol_ok=1;	//DEBUG
	if(f_bat_vol_ok)
	{
		if(f_pv_vol_ok)											     	// charge
		{
			if(f_charge_discharge==0)									//turn off light when charge only
			{
				if(f_work_mode==1 && (load_PWM_on_off==1 || PWM_NMOS ==1))
				{
					load_PWM_on_off = 0;
					IO_MODE;
					PWM_NMOS_ENC =0;
					PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
					f_wait_1s=1;
					cnt_1s=0;
				}	
			}
			
			if(HT8_v_MPPT_PNO.Bat_I < bat_CHG_BATI_Min)
			{
				bat_I_lowdebouce++;
				if(bat_I_lowdebouce >  10)	
				{
					bat_I_lowdebouce=12;
					f_input_remove=1;	
					f_1s_input_detect=1;
				}
			}
			else
				bat_I_lowdebouce=0;
			if(f_input_remove==1 && f_1s_input_detect==1 && P_MOS0_EN==1)    				//input remove detect 
			{
				f_input_remove=0;
				f_1s_input_detect=0;
				P_MOS0_EN=0;
				//_pac0=0;
				//_pa0=1;
				GCC_DELAY(6000);
				//_pa0=0;
				ad_pv_vol=ADC10Data(channel_pv_voltage);		 
				if(ad_pv_vol < (ad_pv_vol_old - threshold))  
				{
					if(debug==1)
					Rs232Out(0xEE);
					stop_charge();
					if(f_charge_discharge)
					{
						load_PWM_on_off = 0;
						IO_MODE;
						PWM_NMOS_ENC =0;
						PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
					}
					ocp_setting(negative_phase);
					offset_bat_isen=ADC10Data(channel_bat_isen);	
				}	
		
//				ad_pv_vol=ADC10Data(channel_pv_voltage);		 
//				if(ad_pv_vol < (ad_pv_vol_old - threshold))  
//				{
//					Rs232Out(0xEE);
//					stop_charge();
//					if(f_charge_discharge)
//					{
//						load_PWM_on_off = 0;
//						IO_MODE;
//						PWM_NMOS_ENC =0;
//						PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
//					}
//					ocp_setting(negative_phase);
//					offset_bat_isen=ADC10Data(channel_bat_isen);	
//				}
				else
				{
					bat_I_lowdebouce=0;
					P_MOS0_EN=1;		
				}	
			}	
			if(f_wait_1s==0 )
			{
				if(f_mppt_charge)
				{
					if(mutexKeyOrIr == irSettingMode)	//亮燈模式切換至mppt充電模式
					{
						mutexKeyOrIr = keySettingMode;
						key1_mode = 1;
					}
					if(f_pv_mppt_vol_ok)
					{
//						_pac0=0;
//						_pa0=~_pa0;
						func_charge();									// charge in MPPT
					}
					else
					{
						if(f_charge)
						{					
							stop_charge();	
							if(f_charge_discharge)
							{
							  load_PWM_on_off = 0;
							  IO_MODE;
							  PWM_NMOS_ENC =0;
						      PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
							}
						}
					}
				}
				else if(f_direct_charge)								// schottky/diode charge directly
				{
					if(P_MOS_EN==1)
					{
						offset_pv_isen=ADC10Data(channel_pv_isen);	
					    ocp_setting(positive_phase);
						offset_bat_isen=ADC10Data(channel_bat_isen);								
					}
					P_MOS0_ENC=0;
					P_MOS0_EN=1;
				    P_MOS_ENC=0;
				    N_MOS_ENC=0;
				    P_MOS_EN = 0;
				    N_MOS_EN = 1;
				    f_charge=1;
				    // _tmpc0	 = 0b00000000;								//PB3,PB4 Normal I/O function 	
				   	_pbs0 = 0b00000000;										//PB0,PB1 Normal I/O function
				}
				
				if(f_charge_discharge)									// charge and discharge turn on together
				{
					if(f_bat_vol_ok)
						func_work();									//turn on light
				}			
			}
		}
		else															// discharge
		{
			if(f_charge)
			{					
				stop_charge();	
				if(f_charge_discharge)
				{
					load_PWM_on_off = 0;
					IO_MODE;
					PWM_NMOS_ENC =0;
					PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
				}
			}										
			if(f_work_mode)
			{
				if(mutexKeyOrIr == keySettingMode)
					mutexKeyOrIr = irSettingMode;
				func_work();
			}				
		}										
	}
	else
	{	
		if(debug==1)
		Rs232Out(0x88);
		stop_work();
		stop_charge();
	}	
}

/**
  * @brief �?					--detect volatge ,current and convert it to decimal data.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void ad_detect()
{
	ad_pv_vol=ADC10Data(channel_pv_voltage);
 	ad_pv_vol_old=ad_pv_vol;			
	ad_pv_isen=ADC10Data(channel_pv_isen);
	ad_bat_vol=ADC10Data(channel_bat_voltage);	 	    
	ad_bat_isen=ADC10Data(channel_bat_isen);
	
	if(ad_pv_isen<offset_pv_isen)		 		//current correct	
		ad_pv_isen=0;	
	else
		ad_pv_isen-=offset_pv_isen;
		
	if(ad_bat_isen<offset_bat_isen)                                                                                                                                                                                                        	 		
		ad_bat_isen=0;
	else
		ad_bat_isen -= offset_bat_isen;

		
	if(f_charge)
	{	
		ad_pv_vol += (ad_pv_isen/10);   		// pv voltage correct
		ad_pv_vol_old=ad_pv_vol;
	}	
	 	
	if(f_charge)							//bat voltage correct	
		ad_bat_vol -= (ad_bat_isen/10);		//  voltage correct - charge
	else
		ad_bat_vol += (ad_bat_isen/10);		//  voltage correct - discharge
	
	if(ad_bat_isen > offset_bat_isen)
	{
		if(f_charge)
		{
		   	if(ad_bat_isen > CHECK_OCP_CHG)  //OCP
		    {
		    	
		    	if(debug==1)
		       Rs232Out(0x77);
			   stop_charge();			   
			   cnt_1s=0;			  						  		       	  				
	    	}
		}			
		else
		{
			if(ad_bat_isen > CHECK_OCP_DISCHG)
			{
				stop_work();
				cnt_1s=0;
			}	
		}
	} 	 
//	/* 此段bat_vol判断有问�?需要修�?*/	 				
//	if(ad_bat_vol>CHECK_V_END_DISCHG && ad_bat_vol<CHECK_V_END_CHG)
//	{
//		if(debounce_bat_vol<20)
//			debounce_bat_vol++;
//		else
//		{
//			debounce_bat_vol = 0;
//			f_bat_vol_ok=1;	
//		}
//	}
//	else
//	{
//		if(debounce_bat_vol>0)
//			debounce_bat_vol--;
//		else
//		{	
//			//f_bat_vol_ok=0;	
//			if(HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max > bat_CHG_BATI_Min)
//			{	
//				HT8_v_MPPT_PNO.MPPT_CHG_BATI_Max -= 10 ;		//cc值减�?00mA
//			}						    
//		}
//	}
	
	if(ad_pv_vol>CHECK_MPPT_VOL_END)
	{
		if(debounce_pv_vol<10)
			debounce_pv_vol++;
		else
		{
			f_pv_vol_ok=1;		  //3V	
			if(ad_pv_vol>CHECK_MPPT_VOL_CHG)
			{
				if(debounce_pv_vol<20)
					debounce_pv_vol++;
				else	
				{
					f_pv_mppt_vol_ok=1;   //4V				
					if(ad_pv_vol>CHECK_MPPT_VOL_MAX)
					{
						f_pv_vol_ok=0;
						f_pv_mppt_vol_ok=0;
					}
				}							
			}
			else
			{
				if(debounce_pv_vol>10)
					debounce_pv_vol--;
				else
				{
					f_pv_mppt_vol_ok=0;
					if(debug==1)
					Rs232Out(0x99);
				}						
			}
		}
	}
	else
	{
		if(debounce_pv_vol>0)
			debounce_pv_vol--;
		else
		{
			f_pv_vol_ok=0;
			f_pv_mppt_vol_ok=0;		
		}
	}	
				
//	HT8_v_MPPT_PNO.pv_V=((unsigned long)ad_pv_vol*960)>>12;		//unit:10mV	
	HT8_v_MPPT_PNO.pv_V=((unsigned long)ad_pv_vol*928)>>12;		//unit:10mV	
	gv16u_PV_I=(((unsigned long)ad_pv_isen*940)>>10);	//unit: 10mA pv電流計算比較特殊，需要進行地電位補償，地線阻抗 �?mΩ,採樣電阻�?5.3mΩ									
//	HT8_v_MPPT_PNO.Bat_V=((unsigned long)ad_bat_vol*480)>>12;					
	HT8_v_MPPT_PNO.Bat_V=((unsigned long)ad_bat_vol*466)>>12;					


	if(HT8_v_MPPT_PNO.Bat_V > CHECK_V_END_DISCHG && HT8_v_MPPT_PNO.Bat_V < CHECK_V_OVP)
	{
		if(debounce_bat_vol<20)
			debounce_bat_vol++;
		else
		{
			//debounce_bat_vol = 0;
			f_bat_vol_ok=1;	
		}
	}
	else
	{
		if(debounce_bat_vol>0)
			debounce_bat_vol--;
		else
		{	
			f_bat_vol_ok=0;							    
		}
	}

		
	if(f_charge)										    	// input limit
	{
		if(HT8_v_MPPT_PNO.pv_V < HT8_v_MPPT_PNO.Bat_V + 80)	
		{
			HT8_v_MPPT_PNO.Duty--;	
		}
	}			
	if(f_opa_phase == negative_phase)		//放電電流檢測	
	HT8_v_MPPT_PNO.Bat_I = (((unsigned long)ad_bat_isen*1800)>>10); //unit: 	10mA，採樣電阻：10mΩ，opa放大倍數�?3	 
	else if(f_opa_phase == positive_phase)	//充電電流檢測	
	HT8_v_MPPT_PNO.Bat_I = (((unsigned long)ad_bat_isen*1144)>>10); //unit: 	10mA，採樣電阻：10mΩ，opa放大倍數�?0
	
}
