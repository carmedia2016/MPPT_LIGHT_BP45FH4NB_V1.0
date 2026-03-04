#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"

#include "Single_Function_Test.h"

/**
  * @brief :						--initial MCU configuration.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_init()
{
	_scc  = 0b01000011;											//bit7-5 010: fsys=fh/4=7.5MHz 
	_wdtc = 0b01010111;											//0.512s overflow
	while(!_hircf);
	
//	while(!key_func())
//	{
//		GCC_CLRWDT();
//	}
	
/**********	adc **********/	
	_sadc0 = 0b00010000;					//left alignment, bit3-0 channel
	_sadc1 = 0b00110010;					//internal Vref 2.4V,clk = fsys/4 = fh/16 = 0.53us
	_sws0  = 0b00001010;					//AN9(Vbat), use internal voltage divide Res,AN10(Vpv+) use external; AN9-1:1,AN10-3:1
//	_sws0  = 0b00001101;					//AN9(Vbat),AN10(Vpv+) use internal voltage divide Res, AN9-1:1,AN10-2:1	
	_adcen = 1;
	
	trim_ocp();	
		
/*************** pin reuse config ***************/		
/***********************
 *	pa1			pa6				
 *	AN9(BAT+)	AN10(PV+)
 **********************/
	_pas0 = 0b00000100;
	_pas1 = 0b00010000;

/***********************
 *	pb0		pb1
 *	pwmh	pwml	
 **********************/
//	_pbs0 = 0b00000101;		//pwm pins的複用在配置互補PWM寄存器OCVPC和cpr中間進行設置，否則電平初始狀態會保持相同

/***********************
 *	pc0		pc1		pc2		pc3					pc4
 *	OCP0	OCP0	OCP1	CTP0B(loadpwm)		int0	
 ***********************/
	_pcs0 = 0b11011000;	
	

/***********************
 *	pd4				
 *	an0		
 ***********************/
	_pds0 = 0b00000000;
/*	_pds1 = 0b00000001;	*/
	_pds1 = 0b00000000;	

/*************** IO state config ***************/			
/***********************	
 *	pa7		pa3 	pa2 	pa0
 *  b		d		dp		pir
 **********************/	
	_pac = 0b01110011;	
	_pa  = 0b00000000;

/***********************
 *	pb7			pb6		pb5		pb4		
 *	chg_sw		e		KEY2/G	key1/F
 ***********************/
	_pbc = 0x00;      
	_pb  &= 0x03;		//不改變pb0 pb1 的默認??
//	_pb  &= 0x83;		//pmos0導??

/***********************	
 *	pc4   
 *	ir										
 **********************/
//	_pcc4 = 1;
//	_pcpu4 = 1;	
			
/***********************	
 *	pd7   pd6	pd5		pd3 	pd2 
 *	d3	  d2	d1		c		a									
 **********************/
	_pdc = 0b00010011;
	_pd  = 0b11100000;
	
/******** int **********/
/* int0	ir signal */
	_integ = 0b00000010;		//falling edge 
	_int0e = 1;
		
	_mfe = 1;
	_ctm1ae = 1;	//IR timing interrput
	//_ctm0pe = 1;	//load pwm
	_tb0e = 1;		//key scan and segment display 
	_tb1e = 1;		//detect pir signal
	
///**********	adc **********/	
//	_sadc0 = 0b00010000;					//left alignment, bit3-0 channel
//	_sadc1 = 0b00110010;					//internal Vref 2.4V,clk = fsys/4 = fh/16 = 0.53us
//	_sws0  = 0b00001010;					//AN9(Vbat), use internal voltage divide Res,AN10(Vpv+) use external; AN9-1:1,AN10-3:1
//	
//	trim_ocp();	

/**********	timer **********/
/* 10bit ctm ctm1		timing IR signal */   
/* 10bie ctm ctm0 		load pwm(反相) */ 	
/* 10bit ptm ptm0		p&n mos pwm,tp1_1 disable */ 
	_ctm1c0 = 0b00010000;	//clk= fsys  
//	_ctm1c0 = 0b00010000;	//clk= fsys/4 
	_ctm1c1 = 0b11000001;	//timer mode ,A compare
	_ctm1al = 413;
	_ctm1ah = 413 >> 8;		//55us
 
	_ctm0c0 = 0b00010011;	//clk = fsys,Buck pwm freq = 19.5KHz,CCRP = 384  //15KHZ-30KHZ
	_ctm0c1 = 0b10100000;	//pwm mode ,pwm output LOW
	_ctm0al = LOAD_PWM_STEP2;
	_ctm0ah = LOAD_PWM_STEP2 >> 8;
			
	_ptmc0  = 0b01010000;	//clk = fh = 30MHz
	_ptmc1  = 0b10101000;	//pwm mode ,pwm output high before CCRA compare
	//_ptmc1  = 0b10100000;	//pwm mode ,pwm output low before CCRA compare

/**********	timebase *************/
/* timebase 0  4ms	key scan and seg display */
/* timebase 1  8ms   detect PIR signal */
	_psc0r = 0b00000010;	//clk = fsub
	_tb0c  = 0b00000011;	//timeout = 4ms , tb0on = 0;
//	_tb0c  = 0b00000100;	//timeout = 8ms , tb0on = 0;
	
	_psc1r = 0b00000010;	//clk = fsub
	_tb1c  = 0b00000110;	//timeout = 32ms , tb1on = 0;
				
}

/**
  * @brief ??					--trim opa .
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */ 
void trim_ocp()
{
#if 0
	u8 i=0;
	_ocp0da = 0b11111111;
	_ocp1da = 0b11111111;		//max ocp value,4.8A
	_ocp0c1 = 0b00100000; 		//20 gain opa
	for(i=0;i<2;i++)
	{
		if(i==0)
		{
			//_ocp0c0=0b01100000; 						// positive phase，input from ocp0I
			_ocp0c0=0b10100000; 						// negative phase，input from ocp0I
		}
		else if(i==1)
		{
			//_ocp0c0=0b10100000; 						// negative phase，input from ocp0I
			_ocp0c0=0b01100000; 						// positive phase，input from ocp0I
		}	
		while(1)
		{
			ad_bat_isen=ADC10Data(channel_bat_isen);	
/*			if(ad_bat_isen>10 && ad_bat_isen<20)*/
			if(ad_bat_isen>5 && ad_bat_isen<10)
			{
				offset_bat_isen=ad_bat_isen;
				break;
			}
			else
			{
				if(_ocp0ocal < 0b00111111)
					_ocp0ocal++;
				else
				break;
			}
		}
/*		if(ad_bat_isen>10 && ad_bat_isen<20)*/
		if(ad_bat_isen>5 && ad_bat_isen<10)
			;
		else
	    {
	    	_ocp0ocal = 0b00111111;
		   	while(1)
			{
				ad_bat_isen=ADC10Data(channel_bat_isen);	
/*				if(ad_bat_isen>10 && ad_bat_isen<20)*/
				if(ad_bat_isen>5 && ad_bat_isen<10)
				{
					offset_bat_isen=ad_bat_isen;
					//offset_bat_isen=(offset_bat_isen+ad_bat_isen)>>1;
					break;
				}
				else
				{	
					if(_ocp0ocal > 0b00000000)
						_ocp0ocal--;
					else
						break;
				}
			} 	
	    }
	    if(i==0)
	    	trim_ocp0_negative= _ocp0ocal;	
	    else
	    	trim_ocp0_positive= _ocp0ocal;	
	}
	
	_ocp1c1=0b00100000; 			//20 gain opa
	_ocp1c0=0b10100000; 			//negative phase，input from ocp1I	
	while(1)
	{
		ad_pv_isen=ADC10Data(channel_pv_isen);	
/*		if(ad_pv_isen>10 && ad_pv_isen<20)*/
		if(ad_pv_isen>5 && ad_pv_isen<10)
		{
			offset_pv_isen=ad_pv_isen;
			break;
		}
		else
		{
			if(_ocp1ocal < 0b00111111)
				_ocp1ocal++;
			else
				break;
		}
	}
/*	if(ad_pv_isen>10 && ad_pv_isen<20)*/
	if(ad_pv_isen>5 && ad_pv_isen<10)
		;
	else
    {
    	_ocp1ocal = 0b00111111;
	   	while(1)
		{
			ad_pv_isen=ADC10Data(channel_pv_isen);	
/*			if(ad_pv_isen>10 && ad_pv_isen<20)*/
			if(ad_pv_isen>5 && ad_pv_isen<10)
			{
				//offset_pv_isen=(ad_pv_isen+offset_pv_isen)>>1;
				offset_pv_isen=ad_pv_isen;
				break;
			}
			else
			{
				if(_ocp1ocal > 0b00000000)
					_ocp1ocal --;
				else
					break;
			}
		} 	
    }
    trim_ocp1_negative= _ocp1ocal;	      
#endif
#if 1
	u8 i;
/* ocp0 trim */	
	_ocp0c0 = 0b11100000;		//ocp0ocp calibration mode
	_ocp0c1 = 0b00100000;		//20 gain opa
	_ocp0ocal = 0b10100000;		//opa calibration mode	
	for(i=0;i<2;i++)
	{
		if(i == 0)
		_ocp0ocal = 0b10100000;		//use negative phase as reference input		
		else
		_ocp0ocal = 0b11100000;		//use positive phase as reference input			
		
		_ocp0ocal &= 0xc0;			//calibration value = 00000
		if(_ocp0cout == 0)			//positive < negative 
		{
		  while(!_ocp0cout)
		  {
			_ocp0ocal ++;
		  }
		}else
		{
		  while(_ocp0cout)
		  {
			_ocp0ocal ++;
		  }		
		}
		if(i == 0)
		trim_ocp0_negative = (_ocp0ocal & 0x3f);
		else 
		trim_ocp0_positive = (_ocp0ocal & 0x3f);
		_ocp0ocal |= 0x3f;			//calibration value = 11111
		if(_ocp0cout == 0)			//positive < negative 
		{
		 	while(!_ocp0cout)
	  		{
				_ocp0ocal --;
	  		}
		}else
		{
	  		while(_ocp0cout)
	  		{
				_ocp0ocal --;
	 	 	}		
		}
		if(i == 0)
		{
			_ocp0ocal = (trim_ocp0_negative + (_ocp0ocal & 0x3f)) >> 1;
			trim_ocp0_negative = _ocp0ocal;
		}
		else 
		{
			_ocp0ocal = (trim_ocp0_positive + (_ocp0ocal & 0x3f)) >> 1;
			trim_ocp0_positive = _ocp0ocal;
		}
	}
	
/* ocp1 trim */	
	_ocp1c0 = 0b11100000;		//ocp calibration mode
//	_ocp1c1 = 0b00100000;		//20 gain opa
	_ocp1c1 = 0b00101000;		//30 gain opa 
/* negative phase calibration */
	_ocp1ocal = 0b10100000;		//opa calibration mode;use negative phase as reference input
	_ocp1ocal &= 0xc0;			//calibration value = 00000
	if(_ocp1cout == 0)			//positive < negative 
	{
		while(!_ocp1cout)
		{
			_ocp1ocal ++;
		}
	}else
	{
		while(_ocp1cout)
		{
			_ocp1ocal ++;
		}		
	}
	trim_ocp1_negative = (_ocp1ocal & 0x3f);
	_ocp1ocal |= 0x3f;			//calibration value = 11111
	if(_ocp1cout == 0)			//positive < negative 
	{
		while(!_ocp1cout)
		{
			_ocp1ocal --;
		}
	}else 
	{
		while(_ocp1cout)
		{
			_ocp1ocal --;
	 	}		
	}
	_ocp1ocal = (trim_ocp1_negative + (_ocp1ocal & 0x3f)) >> 1;
	trim_ocp1_negative = _ocp1ocal;

/* ocp0 config */
	_ocp0c0 = 0b01100000;			//positive_phase
	_ocp0ocal = trim_ocp0_positive;	//opa normal mode
	f_opa_phase = positive_phase;
	_ocp0da = 0b11111111;			//max ocp current

/* ocp1 config */		
	_ocp1c0 = 0b10100000;			//negative phase
/*	_ocp1ocal = trim_ocp1_negative;*/
	_ocp1da = 0b11111111;			//max ocp current
	
/* offset bat isen */
	offset_bat_isen=ADC10Data(channel_bat_isen);	

/* offset pv isen */
	offset_pv_isen=ADC10Data(channel_pv_isen);	
#endif
}

/** 
  * @brief ??					--Switch operational amplifier phase.
  * @param[in]: 					--u8 phase which can be positive_phase or negative_phase
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void ocp_setting(u8 phase)
{
	if(phase==positive_phase)
	{
		_ocp0c0=0b01100000; 				
		_ocp0ocal = trim_ocp0_positive;
		f_opa_phase = positive_phase;
	}
	if(phase==negative_phase)
	{
		_ocp0c0=0b10100000; 	
		_ocp0ocal = trim_ocp0_negative+3;
		f_opa_phase = negative_phase;
	}	
}
