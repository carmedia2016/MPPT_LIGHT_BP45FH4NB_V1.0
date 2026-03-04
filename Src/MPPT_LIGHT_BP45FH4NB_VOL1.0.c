#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"
#include "HT8_Solar_MPPT.h"
#include "Single_Function_Test.h"

#include "Rs232.h"

#define mainLoop 1
#define testLoop 0


/**
  * @brief :						--main system.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
  
volatile unsigned int gv16u_PanelPower;
volatile unsigned int gv16u_PV_I;
extern void  Rs232Out(char);

void main()
{   
#if mainLoop
	Rs232_Init();	
	if(debug==1)
	Rs232Out(0x11);	
	GCC_DELAY(1000);
	GCC_CLRWDT();
	GCC_CLRWDT();	
//										_pac0=0;
//						_pa0=~_pa0;			
	if(_to == 0 || _pdf == 0)										//perform once when power on or wdt overflow 
	{ 	 
//										_pac0=0;
//						_pa0=~_pa0;	
		if(debug==1)		
		Rs232Out(0x22);			
		func_init();	
		flag_charge._Byte=0;
		flag_workstage._Byte=0;
		flag_other._Byte=0;
		flag_other1._Byte=0;
		flag_other2._Byte=0;
		
//		f_work_mode=1;   											// default: work in pir mode
//		f_pir_mode=1;
		key1_mode=1;
		key2_func=0;
		mutexKeyOrIr = keySettingMode;
		Digital3_display[0].hundred=null;
		Digital3_display[0].decade=key1_mode;
		Digital3_display[0].single=null;
			
		cnt_item=0;
		f_2_dp=0;
		f_3_dp=0;
		charge_phase=charge_init;
		f_mppt_charge=1;
		bat_I_lowdebouce=0;		
	}
	_emi=1;															// emi on
	timer_on_off=1; 												// 5ms timer on
	PIR_Scan_on_off = 1;											// pir scan on 	
	Rs232_Init();	
	while(1)
	{  
		//ir_process();												// process ir data	
		Primary_Fun();
		deal_data();		//1s				
	}	
#endif

#if testLoop						//buck & adc & segment test
//	Uart_Init();
	Buck_Pwm_Test();
//	func_init();
//	IO_MODE;
//	PWM_NMOS_ENC =0;
//	PWM_NMOS=0;				//負載pwm pin為普通io並關閉nmos
//	PWM_MODE;
//	load_PWM_on_off = 1;
	while(1)
	{
/*		Rs232_Send_Str("Hello world\r\n",13);*/
		ADC_Test(channel_bat_voltage);		
		ADC_Test(channel_pv_voltage);
		ADC_Test(channel_bat_isen);
		ADC_Test(channel_pv_isen);	
		if(key_func() == key2_press)
		{
			HT8_v_MPPT_PNO.Duty ++;
			_ptmal = HT8_v_MPPT_PNO.Duty;
			_ptmah  = 0;
		}	
		GCC_CLRWDT();
	}	
#endif
}

void Primary_Fun()
{
	if(f_setting_mode==0)		
	{			
		if(f_10ms==1)											//10ms
		{
			f_10ms=0;
			_emi=0;
			ad_detect();										// voltage , current detect	
			_emi=1;
			GCC_CLRWDT();			
			charge_or_discharge();								// charge process and discharge process
		}
		GCC_CLRWDT();	
	}
				
}

/**
  * @brief :						--send data to pc
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void pcData()
{
//	Rs232Out(0x11);
//	Rs232Out(300>>8);
//	Rs232Out(300);
	/* 串口發送ibat，vbat,ipv，vpv,電池功率，太陽能板功??*/
//    _pac0 = 0;
//	_pa0 = 1;	//toggle
    /* bat */
	//Rs232_Send_Str("I: ",2);

//	Rs232_Send_Data(HT8_v_MPPT_PNO.Bat_I);
	Rs232Out(HT8_v_MPPT_PNO.Bat_I>>8);
	Rs232Out(HT8_v_MPPT_PNO.Bat_I);
	//Rs232_Send_Str("v: ",2);

//	Rs232_Send_Data(HT8_v_MPPT_PNO.Bat_V);
	Rs232Out(HT8_v_MPPT_PNO.Bat_V>>8);
	Rs232Out(HT8_v_MPPT_PNO.Bat_V);	
	/* pv */	
//	Rs232_Send_Str("I: ",2);

//	Rs232_Send_Data(gv16u_PV_I);
	Rs232Out(gv16u_PV_I>>8);
	Rs232Out(gv16u_PV_I);	
//	Rs232_Send_Str("v: ",2);

//	Rs232_Send_Data(HT8_v_MPPT_PNO.pv_V);
	Rs232Out(HT8_v_MPPT_PNO.pv_V>>8);
	Rs232Out(HT8_v_MPPT_PNO.pv_V);		
						
	/* power */
//	Rs232_Send_Str("  bat pwr: ",11);
//	Rs232_Send_Data(num_bat_power);
//	Rs232_Send_Str("  pv pwr: ",10);
//	Rs232_Send_Data(gv16u_PanelPower);			
//	/* duty */
//	Rs232_Send_Str("  duty: ",6);
//	Rs232_Send_Data(gv_MPPT_PNO.Duty);
//	/* efficiency */
//	Rs232_Send_Str("  effi: ",8);
//	Rs232_Send_Data(num_effi);
//	Rs232_Send_Str("\r\n",2);				
//	_pa0 = 0;	//toggle								
}

/**
  * @brief :						--INT0 process,  receive ir data
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
DEFINE_ISR(int0, 0x14) 
{
  	static unsigned char  j=1;
	if(f_startflag)                         
    {
//    	timer_on_off=0;
    	if(f_recvGuidOrDataBit == recvGuidance)
    	{
    		if((irtime>=160) && (irtime<251))							//guidance code 
    		{
    			irtime=0;
       			irbitcnt=0;
       			f_recvGuidOrDataBit = recvDataBit;
    		}
    		else{
	  	 	 	irbitcnt=0;
			 	f_startflag=0;
				capture_on_off = 0;										//timeout ,timer off ,end			
			 	irdata=0;	   
			 	timer_on_off=1;
			 	return;				
    		}
    	}
    	else
    	{
    		timer_on_off=0;
  	  		if((irtime <= 10) || (irtime >= 54))	
      		{
	  		 	 irbitcnt=0;
				 f_startflag=0;
				 capture_on_off = 0;									//timeout ,timer off ,end			
				 irdata=0;	
				 timer_on_off=1;
				 return;
    	  	} 	  			
    		if(irbitcnt!=0 && irbitcnt!=33)
    		{
    			if(j<=8) 												//deal data per byte 
    			{   			
	    			if(irtime> 25)   									// 31*55.07us=1707us
	    			{
	    				irdata|=0x80;
	    			}
	    			irtime=0;		    			
	    	        if(j<8)
			        {
			            irdata>>=1;
			        }
			        j++; 
			        if(j==9)	
			        	j=1;		        		        
    			} 			   		
    		}
    		if(irbitcnt==8)												//save data 
    			IRcord[0]=irdata;
    		if(irbitcnt==16)
    			IRcord[1]=irdata;
    		if(irbitcnt==24)
    			IRcord[2]=irdata;
    		if(irbitcnt==32)
    			IRcord[3]=irdata;
    	}		    		    		    			
    	irbitcnt++;
    	if(irbitcnt==33)
    	{
     		f_irok=1;
     		irbitcnt=0;
     		f_startflag=0;
     		capture_on_off=0;										//end receive , timer off	
			irdata=0;	
			timer_on_off=1;	
    	}
    }
    else
    {
//    	timer_on_off=0;
        irtime=0;
        f_startflag=1;
        f_recvGuidOrDataBit = recvGuidance;
        j=1;
        capture_on_off=1;											//fall edge occur ,  timer on
    }
}

/**
  * @brief ??					--timbase0 process ,  used as timing , key scan , digital tube display 
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
DEFINE_ISR(tb0, 0x30)
{
	_emi = 1;
	
//							_pac0=0;
//						_pa0=~_pa0;
								
	DIG1_EN=1,DIG2_EN=1,DIG3_EN=1;	
//	func_keyscan();						
	cnt_1s++;
    cnt_10ms++;
    cnt_100ms++;
	if(cnt_10ms>=5) //20ms
	{
		cnt_10ms=0;
		f_10ms=1;		
		if(f_setting_mode)		
		{
			f_1s_display=1;		//馬上響應按鍵或者紅??
			cnt_1s = 0;			//1s顯示重新計數，不影響下一個顯示的時長
			if(mutexKeyOrIr == irSettingMode)
			{
				if(++cnt_4s > 20)		//400ms
				{
					cnt_4s=0;
					f_setting_mode=0;
					cnt_1s = 0;	//1s顯示重新計數，不影響下一個顯示的時長
					f_wait_1s =0;
				}	
			}
			if(mutexKeyOrIr == keySettingMode)
			{				
				if(++cnt_4s > 100)	//2s
				{		
					cnt_4s = 0;			
					f_setting_mode = 0;
					cnt_1s = 0;	//1s顯示重新計數，不影響下一個顯示的時長		
				}
				if(cnt_4s > 20)		//400ms防連按
				{
					f_wait_1s =0;
				}
			}
		}				
	}	
	if(cnt_100ms>=50) //200ms
	{			
		cnt_100ms=0;
		f_100ms=1;			
	}			
	if(cnt_1s>=250) 
	{			
		cnt_1s=0;
		f_1s_display=1;	
		f_1s_pir=1;
		f_1s_input_detect=1;
		if(f_wait_1s==1)
			f_wait_1s=0;		
	}
//	func_display();
}

/**
  * @brief :						--timebase1 process,  generate pir flag,check every 4ms
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
DEFINE_ISR(tb1, 0x34) 
{
	_emi = 1;
	if(pir_state)
	f_pir_occur = 1;	
}

/**
  * @brief ??					--ctm1 & ctm0 process,ctm1 calculate time between forward falling edge and backward falling edge,ctm0 generate PWM on NMOS
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
DEFINE_ISR(ctm1, 0x20)    												//trigger per 55us 
{
	_emi = 1;
	if(_ctm1af == 1)	
	{
	  _ctm1af = 0;
  	  irtime++;  														//calculate time between forward fall edge and backward fall edge
//  	 if(f_recvGuidOrDataBit = recvGuidance)
//  	 {
  	  if(irtime >= 254)	
      {
 	 	 irbitcnt=0;
		 f_startflag=0;
		 capture_on_off = 0;									//timeout ,timer off ,end			
		 irdata=0;	
		 timer_on_off=1;
		 return;
 	  } 
//  	 }
//  	 else{
//  	  	if(irtime >= 47)	
//      	{
// 	 		 irbitcnt=0;
//			 f_startflag=0;
//			 capture_on_off = 0;									//timeout ,timer off ,end			
//			 irdata=0;	
//			 timer_on_off=1;
//			 return;
// 		}  		 	
//  	 }	  				  
    }
    else
    {
    	_ctm0pf = 0;   	
    }
     
}



