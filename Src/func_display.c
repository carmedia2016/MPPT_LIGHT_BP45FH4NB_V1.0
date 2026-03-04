#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"
#include "HT8_Solar_MPPT.h"
#include "Rs232.h"
extern volatile unsigned int gv16u_PanelPower;
extern volatile unsigned int gv16u_PV_I;
/**
  * @brief ：						--deal different data per 1s.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void deal_data()
{
	if(f_1s_display==1 && f_100ms==0)									// flash data once per 1s 
	{
		f_1s_display=0;		
/*		ntc_detect();*/

										_pac0=0;
					//	_pa0=1;	
						_emi=0;
		Rs232Out(0xbb);
		GCC_CLRWDT();
		pcData();
		GCC_CLRWDT();
		_emi=1;
	//	_pa0=0;	

		if(f_setting_mode)
			cnt_item=0;
		else
		{
			if(cnt_item<5)	
				cnt_item++;	
			else
				cnt_item=0;				
		}
		
		if(cnt_item==0)
		{
			num_bat_power=((unsigned long)HT8_v_MPPT_PNO.Bat_V*HT8_v_MPPT_PNO.Bat_I)/100;
			gv16u_PanelPower = ((unsigned long)gv16u_PV_I*HT8_v_MPPT_PNO.pv_V)/100;	//calculate Power(unit:10mW)		
			num_effi=((unsigned long)num_bat_power*10000/gv16u_PanelPower)+200;  	//  num_bat_power negative deiation ; gv16u_PanelPower positive deviation ;effi negative deiation																		  // effi correct 2%
		}
		GCC_CLRWDT();		
					
		if(mode==1)
		{
			switch(cnt_item)
			{	
				case 0:	
				func_deal_data(0);
						break;
				case 1:	
						func_deal_data(HT8_v_MPPT_PNO.pv_V);
						break;
				case 2:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						break;
				case 3:	
						if(f_charge==1 || f_direct_charge==1 )
							func_deal_data(gv16u_PanelPower);
						else
							func_deal_data(0);
						break;
				case 4:	
						func_deal_data(num_bat_power);
						break;
				case 5:	
						if(f_charge==1)
							func_deal_data(num_effi);
						else
							func_deal_data(0);
						break;	
			}		
		}
		if(mode==2)
		{
			switch(cnt_item)
			{
				case 0:	
						func_deal_data(0);
						break;
				case 1:	
						func_deal_data(num_effi);
						break;
				case 2:	
						func_deal_data(num_effi);
						break;
				case 3:	
						if(f_charge==1|| f_direct_charge==1 )
							func_deal_data(num_effi);
						else
							func_deal_data(0);
						break;
				case 4:	
						func_deal_data(num_effi);
						break;
				case 5:	
						if(f_charge==1|| f_direct_charge==1)
							func_deal_data(num_effi);
						else
							func_deal_data(0);
						break;	
			}
		}
		if(mode==3)
		{
			switch(cnt_item)
			{
				case 0:	
						func_deal_data(0);
						break;
				case 1:	
						func_deal_data(gv16u_PV_I);
						break;
				case 2:	
						func_deal_data(gv16u_PV_I);
						break;
				case 3:	
						if(f_charge==1|| f_direct_charge==1 )
							func_deal_data(gv16u_PV_I);
						else
							func_deal_data(gv16u_PV_I);
						break;
				case 4:	
						func_deal_data(gv16u_PV_I);
						break;
				case 5:	
						if(f_charge==1|| f_direct_charge==1)
							func_deal_data(gv16u_PV_I);
						else
							func_deal_data(gv16u_PV_I);
						break;
			}
		}
		if(mode==4)
		{	
			switch(cnt_item)
			{				
				case 0:	
						func_deal_data(0);
						break;
				case 1:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						break;
				case 2:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						break;
				case 3:	
						if(f_charge==1|| f_direct_charge==1 )
							func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						else
							func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						break;
				case 4:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						break;
				case 5:	
						if(f_charge==1|| f_direct_charge==1)
							func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						else
							func_deal_data(HT8_v_MPPT_PNO.Bat_I);
						break;
			}
		}	
		if(mode==5)
		{
			switch(cnt_item)
			{
				case 0:	
						func_deal_data(0);
						break;
				case 1:	
						func_deal_data(HT8_v_MPPT_PNO.pv_V);
						break;
				case 2:	
						func_deal_data(HT8_v_MPPT_PNO.pv_V);
						break;
				case 3:	
						if(f_charge==1|| f_direct_charge==1 )
							func_deal_data(HT8_v_MPPT_PNO.pv_V);
						else
							func_deal_data(HT8_v_MPPT_PNO.pv_V);
						break;
				case 4:	
						func_deal_data(HT8_v_MPPT_PNO.pv_V);
						break;
				case 5:	
						if(f_charge==1|| f_direct_charge==1)
							func_deal_data(HT8_v_MPPT_PNO.pv_V);
						else
							func_deal_data(HT8_v_MPPT_PNO.pv_V);
						break;
			}
		}	
	    if(mode==6)
		{
			switch(cnt_item)
			{
				case 0:	
						func_deal_data(0);
						break;
				case 1:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						break;
				case 2:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						break;
				case 3:	
						if(f_charge==1|| f_direct_charge==1 )
							func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						else
							func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						break;
				case 4:	
						func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						break;
				case 5:	
						if(f_charge==1|| f_direct_charge==1)
							func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						else
							func_deal_data(HT8_v_MPPT_PNO.Bat_V);
						break;	
			}																											
		}		
	}
	GCC_CLRWDT();	
}


/**
  * @brief ：						--seperate number into single digit and save in buffer.
  * @param[in]: 					--unsigned int.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_deal_data(unsigned int num)
{
	U16 datanum;
	if(cnt_item==0)  
	{
		f_2_dp=0;
		f_3_dp=0;
		if(mutexKeyOrIr == keySettingMode)
		{
			Digital3_display[0].hundred = null;
			Digital3_display[0].decade = key1_mode;
			Digital3_display[0].single = null;	
		}else{
			//Digital3_display[0].decade=irMasterMode;
			//Digital3_display[0].single=irSubMode;
			/* PIR MODE */
			if(irMasterMode == 3){
				Digital3_display[0].hundred = 5;	
				Digital3_display[0].decade = E;
				Digital3_display[0].single = N;							
				}
			/* 2H+PIR */
			else if(irMasterMode == 4){
				Digital3_display[0].hundred = null;	
				Digital3_display[0].decade = 2;
				Digital3_display[0].single = H;											
			}
			/* 4H+PIR */
			else if(irMasterMode == 5){
				Digital3_display[0].hundred = null;	
				Digital3_display[0].decade = 4;
				Digital3_display[0].single = H;							
			}
			/* 6H+PIR */
			else if(irMasterMode == 6){
				Digital3_display[0].hundred = null;	
				Digital3_display[0].decade = 6;
				Digital3_display[0].single = H;							
				}
			/* ALWAYS ON */
			else if(irMasterMode == 7){
				Digital3_display[0].hundred = null;	
				Digital3_display[0].decade = 0;
				Digital3_display[0].single = N;											
				}
			/* OFF */
			else if(irMasterMode == 8){
				Digital3_display[0].hundred = 0;	
				Digital3_display[0].decade = F;
				Digital3_display[0].single = F;											
				}
		}		
	}
	else		
	{	
		/* OFF */
		if(irMasterMode == 8 && mutexKeyOrIr == irSettingMode){
			Digital3_display[cnt_item].hundred = 0;	
			Digital3_display[cnt_item].decade = F;
			Digital3_display[cnt_item].single = F;													
		}else{		
			if(num<1000)
			{
				f_3_dp=1;
				f_2_dp=0;
				datanum=num;
			}
			else
			{
				if(num>10000)
					num=9999;
				f_3_dp=0;
				f_2_dp=1;
				datanum=num/10;
			}				
				Digital3_display[cnt_item].single=datanum%10;
				Digital3_display[cnt_item].decade=(datanum/10)%10;
				Digital3_display[cnt_item].hundred=datanum/100;			
		}		
	}		
}


/**
  * @brief ：						--show buffer number in order.
  * @param[in]: 					--none.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_display()
{
//#define f_display_s_d_h1			flag_other2.bits.b3
//#define f_display_s_d_h2			flag_other2.bits.b4
	if(f_display_s_d_h1 == 0)
	{
		DIG3_EN = 1;
		func_show_num(Digital3_display[cnt_item].single);
//		if(cnt_item != 0)		
			DIG1_EN = 0;
		f_display_s_d_h1 = 1;
		f_display_s_d_h2 = 0;		
	}
	else 
	{
		if(f_display_s_d_h2 == 0)
		{
			DIG1_EN = 1;
			func_show_num(Digital3_display[cnt_item].decade);
			if(f_2_dp==1)
				DIGDP = 1;
//			if(cnt_item!=0)	
			DIG2_EN = 0;
			f_display_s_d_h1 = 1;	
			f_display_s_d_h2 = 1;
		}
		else
		{
			DIG2_EN = 1;
			func_show_num(Digital3_display[cnt_item].hundred);
			if(f_3_dp==1)
				DIGDP=1;
//			if(cnt_item!=0)	
			DIG3_EN=0;
			f_display_s_d_h1 = 0;
			f_display_s_d_h2 = 0;
		}
	}
}


/**
  * @brief ：						--show num.
  * @param[in]: 					--U8.
  * @param[in]: 					--none.
  * @retval:  						--none.
  */
void func_show_num(U8 num)
{	
	
	switch(num)
	{
		case 0:	display0;
				break;
		case 1:	display1;
				break;
		case 2:	display2;
				break;
		case 3:	display3;
				break;
		case 4:	display4;
				break;
		case 5:	display5;
				break;
		case 6:	display6;
				break;
		case 7:	display7;
				break;
		case 8:	display8;
				break;
		case 9:	display9;
				break;
		case E: displayE;
				break;
		case H: displayH;
				break;
		case F: displayF;
				break;
		case N: displayN;
				break;						
		case null: noDisplay;
				break;								
		default:
				break;																																	
	}
}

