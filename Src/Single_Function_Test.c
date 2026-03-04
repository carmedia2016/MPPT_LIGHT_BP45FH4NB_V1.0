#include "BP45FH4NB.h"
#include "Single_Function_Test.h"
#include "define.h"
#include "variable.h"
#include "HT8_Solar_MPPT.h"
#include "Rs232.h"

extern volatile unsigned int gv16u_PV_I;

/**
  * @brief 	數碼管顯示測試
  * @param	data：要顯示的數據
  * @retval	
  */
void Segment_Function_Test(u16 data)
{
	u8 thousand,hundred,ten,unit;
//	thousand = data/1000;
	hundred  = data%1000/100;
	ten = data%1000%100/10;
	unit = data%1000%100%10;			
	
	DIG3_EN = 0;
	func_show_num(hundred);
	GCC_DELAY(12000);
	DIG3_EN = 1;

	DIG2_EN = 0;
	func_show_num(ten);
	GCC_DELAY(12000);		
	DIG2_EN = 1;

	DIG1_EN = 0;
	func_show_num(unit);
	GCC_DELAY(12000);
	DIG1_EN = 1;
	
	GCC_CLRWDT();
}

/**
  * @brief 	buck拓撲測試
  * @param	
  * @retval	
  */
void Buck_Pwm_Test()
{
/* charge switch state */ 
	P_MOS0_ENC = 0;
	P_MOS0_EN = 1;			//open PMOS	
	
	func_init();
	Rs232_Init();
		
/* pwm config */ 	
	HT8_v_MPPT_PNO.Duty = 98;				
	_ptmal  = HT8_v_MPPT_PNO.Duty;
	_ptmah  = 0;			//60% negative duty

	_ptmrpl = 200;
	_ptmrph = 0;			//Buck pwm freq = 150KHz
	
/* 互補輸出配置順序 ocvpc → pbs0 → cpr ,改變順序會影響AX CX的初始電平導致短路 */
//	_ocvpc  = 0b00000111;	//ocp,ovp on,config buck pwm pins output state 	
	_ocvpc  = 0b00001100;	//ocp,ovp off,config buck pwm pins output state
	_cpr    = 0b11100110;	//prescaler on,fd = fh, PWMH = C,PWML = D
//	_cpr    = 0b10000110;	//prescaler on,fd = fh, PWMH = A,PWML = B
//	_cpr    = 0b10100110;	//prescaler on,fd = fh, PWMH = A,PWML = D
//	_cpr    = 0b11000110;	//prescaler on,fd = fh, PWMH = C,PWML = B

	_pton   = 1;			//start buck pwm
	_pbs0   = 0b00000101;	//pb1 = pwml , pb0 = pwmh;  BUCK PWM 的管腳複用一定要在配置好OCVPC寄存器後打開，否則管腳電平會出現異常導致NMOS打開		
}

#define directChage 0
#define buckCharge  1
/**
  * @brief 	adc測試，ad值通過串口發送
  * @param	channel：測試通道
  * @retval		
  */
void ADC_Test(u8 channel)
{
/*	static volatile u16 ad_Value __attribute__((at(0x1f8)));*/
	_emi = 0;
		GCC_CLRWDT();
		if(channel == channel_bat_voltage)
		{
			ad_bat_vol = ADC10Data(channel_bat_voltage); 			
//			gv_MPPT_PNO.Bat_V=((unsigned long)ad_bat_vol*480)>>12;
			HT8_v_MPPT_PNO.Bat_V=((unsigned long)ad_bat_vol*466)>>12;					
			Rs232_Send_Str("adVbat: ",8);
			Rs232_Send_Data(ad_bat_vol);			
			Rs232_Send_Str("  Vbat: ",8);
			Rs232_Send_Data(HT8_v_MPPT_PNO.Bat_V);			
		}  
		else if(channel == channel_pv_voltage)
		{
			ad_pv_vol = ADC10Data(channel_pv_voltage);
//			gv_MPPT_PNO.pv_V=((unsigned long)ad_pv_vol*960)>>12;		//unit:10mV	
			HT8_v_MPPT_PNO.pv_V=((unsigned long)ad_pv_vol*928)>>12;		//unit:10mV	
			Rs232_Send_Str("  adVpv: ",9);
			Rs232_Send_Data(ad_pv_vol);			
			Rs232_Send_Str(" Vpv: ",6);
			Rs232_Send_Data(HT8_v_MPPT_PNO.pv_V);	
		}
		else if(channel == channel_bat_isen)
		{
			ad_bat_isen = ADC10Data(channel_bat_isen);//+20;
			Rs232_Send_Str("  ad bat:",9);
			Rs232_Send_Data(ad_bat_isen);	
#if directChage													
			/* 直充電流測試 */
//			gv_MPPT_PNO.Bat_I = (((unsigned long)ad_bat_isen*1144)>>10); 	//unit:10mA，採樣電阻：10mΩ 1024 steps
			HT8_v_MPPT_PNO.Bat_I = (((unsigned long)ad_bat_isen*1105)>>10); 	//根據實際ad值優化
#endif
#if buckCharge
			/* buck充電測試*/
			HT8_v_MPPT_PNO.Bat_I = (((unsigned long)ad_bat_isen*1135)>>10); 	//根據實際ad值優化
#endif
			Rs232_Send_Str("  Ibat: ",8);
			Rs232_Send_Data(HT8_v_MPPT_PNO.Bat_I);			
		}
		else if(channel == channel_pv_isen)
		{
			ad_pv_isen = ADC10Data(channel_pv_isen);
			Rs232_Send_Str("  ad pv:",8);
			Rs232_Send_Data(ad_pv_isen);
#ifdef directChage														
			/* 直充電流測試 */										
//			gv16u_PV_I=(((unsigned long)ad_pv_isen*1396)>>10);		//unit: 10mA pv電流計算比較特殊，需要進行地電位補償，地線阻抗 ：3.27mΩ,採樣電阻： 5.35mΩ									
//			gv16u_PV_I=(((unsigned long)ad_pv_isen*1069)>>10);		//unit: 10mA pv電流計算比較特殊，需要進行地電位補償，地線阻抗 ：6mΩ,採樣電阻： 5.22mΩ，放大倍數30，反相端外部串接2k電阻。									
			gv16u_PV_I=(((unsigned long)ad_pv_isen*1037)>>10);		//根據實際ad值優化	
#endif
#ifdef buckCharge
			/* buck充電測試*/
			gv16u_PV_I=(((unsigned long)ad_pv_isen*940)>>10);		//根據實際ad值優化									
#endif
			Rs232_Send_Str("  Ipv: ",7);
			Rs232_Send_Data(gv16u_PV_I);
			Rs232_Send_Str("\r\n",2);
		}	
}
//
///**
//  * @brief 	UART初始化
//  * @param	
//  * @retval		
//  */
//void Uart_Init()
//{
//	// ***********UART IO CONFIGER TX_PD6;RX_PD5*********	
///* pin config*/
//	_pbs1 = 0b00010100;
//	_ifs =  0b00000000;
///* ur config */	
//	_simc0 = 0b00010000;	//UR Mode
//	_uucr1 = 0b10000000;	//data format
//	_uucr2 = 0b11101100;	//ur enable
//	_uucr3 = 0b00000000;    
//	_ubrg = 194;			//baud = 9600
///* int config */	
//	_usimf = 0;
//	_usime = 1;
//	_emi = 1;
//}
//
///**
//  * @brief 	UART 發送數據
//  * @param	
//  * @retval		
//  */
//void Uart_Send_Data()
//{
//	_utxr_rxr = 0x55;
//	while(!_utidle);
//	while(1)
//	{
//		GCC_CLRWDT();
//	}
//}
//
///**
//  * @brief 	UART 接收數據並發送
//  * @param	
//  * @retval		
//  */
//DEFINE_ISR(UR,0x38)
//{
//	u8 rx_data;
//	
//	while(!_uridle);
//	rx_data = _utxr_rxr;
//	
//	_utxr_rxr = 0x66;
//	while(!_utidle);			
//
//	_utxr_rxr = rx_data;
//	while(!_utidle);	
//}
//
/**
  *	  輪詢版按鍵
  */
void key_init()
{
	/* input mode */
	key1c = 1;						
	key2c = 1;		
	/* pull high enable */				
	key1_ph = 1;	
	key2_ph = 1;				
}

void key_reset()
{
	/* output mode */
	key1c = 0;						
	key2c = 0;		
	/* pull high disable */				
	key1_ph = 0;	
	key2_ph = 0;				
	
}

/**
  * 功能：返回鍵值，不支持連按
  * 參數：無
  * 返回值：1，2-返回鍵值； 0-按鍵無動作
  */
u8 key_func()
{
	volatile static u8 key_state = 0;
	key_init();
	/* 按下檢測 */
	if(key1 == 0 || key2 == 0)
	{
		if(key_state == 0)
		{
			GCC_DELAY(10000);			//延時消抖5ms
			/* 按鍵按下標誌位置位 */
			key_state = 1;
			/* 返回鍵值 */
			if(key1 == 0)
			return key1_press;
			else 
			return key2_press;
		}
		else return key_no_press;
	}
	/* 按鍵無動作 */
	else 
	{
		/* 鬆手檢測 */
		if(key_state == 1)
		{
			if(key1 == 1 && key2 == 1)
			{
				GCC_DELAY(10000);
				if(key1 == 1 && key2 == 1)
				key_state = 0;
				return key_no_press;
			}
		}
		/* 無按鍵按下 */
		else
		return key_no_press;
	}		
	key_reset();
}

