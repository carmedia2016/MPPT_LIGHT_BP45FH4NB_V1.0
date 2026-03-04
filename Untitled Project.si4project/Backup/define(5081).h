#ifndef _DEFINE_H__
#define _DEFINE_H__

#include "BP45FH4NB.h"

typedef       unsigned char     	   u8;   //8 bits 
typedef       unsigned int      	   u16;  //16 bits
typedef       unsigned long int        u32;  //32 bits
typedef       signed char     	   	   s8;   //8 bits 
typedef       signed int      	       s16;  //16 bits
typedef       signed long int          s32;  //32 bits
typedef       unsigned char     	   U8;   //8 bits 
typedef       unsigned int      	   U16;  //16 bits
typedef       unsigned long int        U32;  //32 bits
typedef       signed char     	   	   S8;   //8 bits 
typedef       signed int      	       S16;  //16 bits
typedef       signed long int          S32;  //32 bits
typedef unsigned char byte;
typedef unsigned int  word;
typedef unsigned long int Dword;

typedef union _byte
{
	byte _Byte;
	struct 
	{
		byte b0 : 1;
		byte b1 : 1;
		byte b2 : 1;
		byte b3 : 1;
		byte b4 : 1;
		byte b5 : 1;
		byte b6 : 1;
		byte b7 : 1;
	}bits;
}FLAG_Byte;

typedef union _word
{
    byte  _Byte;
    word  _Word;
  struct
  {
    byte b0 : 1;
    byte b1 : 1;
    byte b2 : 1;
    byte b3 : 1;
    byte b4 : 1;
    byte b5 : 1;
    byte b6 : 1;
    byte b7 : 1;
    byte b8 : 1;
    byte b9 : 1;
    byte b10 : 1;
    byte b11 : 1;
    byte b12 : 1;
    byte b13 : 1;
    byte b14 : 1;
    byte b15 : 1;
  }Bits;
}FLAG_Word;

struct digital3_display
{
	u8	single;
	u8  decade;
	u8  hundred;
};

/************   work/discharge  *******************/
//volatile FLAG_Byte 		flag_workstage;
#define f_always_on 			flag_workstage.bits.b0
#define f_pir_mode  			flag_workstage.bits.b1
#define f_timing_pir_mode  		flag_workstage.bits.b2
#define f_timing1_mode  		flag_workstage.bits.b3
#define f_timing2_mode  		flag_workstage.bits.b4
#define f_timing3_mode  		flag_workstage.bits.b5
#define f_power_off     		flag_workstage.bits.b6
#define f_pir_occur     		flag_workstage.bits.b7

///************   charge  *******************/
//volatile FLAG_Byte		 	flag_charge;
#define f_direct_charge 		flag_charge.bits.b0
#define f_mppt_charge 			flag_charge.bits.b1
#define f_charge_discharge 		flag_charge.bits.b2
#define f_charge 				flag_charge.bits.b3
#define f_charge_FULL			flag_charge.bits.b4
#define f_input_remove			flag_charge.bits.b5

/************   other  *******************/
#define f_haltmode 					flag_other.bits.b0
#define f_work_mode 				flag_other.bits.b1
#define f_simulation_mode 			flag_other.bits.b2
#define f_100ms 					flag_other.bits.b3
#define f_3_dp						flag_other.bits.b4
#define f_2_dp 						flag_other.bits.b5
#define f_1s_display 				flag_other.bits.b6
#define f_10ms 						flag_other.bits.b7

#define f_wait_1s 					flag_other1.bits.b0
#define f_1s_input_detect 			flag_other1.bits.b1
#define f_bat_vol_ok 				flag_other1.bits.b2
#define f_pv_vol_ok 				flag_other1.bits.b3
#define f_pv_mppt_vol_ok 			flag_other1.bits.b4
#define f_wait_100ms 				flag_other1.bits.b5
#define f_setting_mode 				flag_other1.bits.b6
#define f_irok 						flag_other1.bits.b7
/* ir flag*/
#define f_startflag 				flag_other2.bits.b0
#define f_recvGuidOrDataBit			flag_other2.bits.b7
#define recvGuidance				0
#define recvDataBit					1

#define f_pir_timeout 				flag_other2.bits.b1
#define f_1s_pir					flag_other2.bits.b2	

#define f_display_s_d_h1			flag_other2.bits.b3
#define f_display_s_d_h2			flag_other2.bits.b4

#define f_opa_phase					flag_other2.bits.b5		

#define mutexKeyOrIr				flag_other2.bits.b6		//0-key 1-ir
#define keySettingMode				0
#define irSettingMode				1
	
/* phase number */
#define charge_init 		0
#define charge_bat_detect 	1
//#define charge_mppt_cv		2
//#define charge_mppt_cc 		3
#define charge_complete		2
#define bat_scc				0
#define bat_cc				1
#define bat_cv				2
/* end phase number */

///* Ibat unit : 10mA*/
//#define cnt_bat				1	//	count of parallel battery 
//#define SCC_I				20	//	200ma 	 
//#define CC_I				150	//	1500ma
//#define CV_I				150	//	150ma
//#define Delta_I_SCC			3	//	30ma
//#define Delta_I_CC			3	//	30ma
//#define Delta_I_CV			3	//	30ma
//#define CHECK_OCP			200	//	2A

//   電池參數及充放電參數設定	//
/************   mppt setting  *******************/
#define pwm_Duty_sum  			250		//Duty Total series PWM佔空比級數，由MCU寄存器限制，將影響拓撲頻�?f=fh/sum, 建議 100K<f<300K ，即 100<pwm_Duty_sum<300
#define pwm_Duty_min  			25		//Duty min			PWM佔空比下限，由MCU寄存器限制，建議�?0.1*pwm_Duty_sum
#define pwm_Duty_max  			238		//Duty max			PWM佔空比上限，由MCU寄存器限制，建議�?0.95*pwm_Duty_sum
#define pwm_Dutysize  			1		//					擾動步長，影響跟蹤效率和跟蹤速度和輸出紋波，建議�?~3
#define pwm_PNO_Time  			130		//100*100ms  = 10s	擾動週期，影響跟蹤效率和跟蹤速度，建議取50~150

/* unit 10mV  */
#define bat_CHG_BATV_MaxAdjust  350		//3.57				電池最大充電電壓調整，電壓紋波，建議取 bat_CHG_BATV_Max-(3~5)
#define bat_CHG_BATV_Max  		360		//3.60V				電池最大充電電壓，截止充電電壓，建議根據電池特性取最大�?

/* unit 10mA  */	
#define bat_CHG_BATI_Min  		10		//100mA				最小充電電流，截止充電電流
#define bat_CHG_BATI_Max  		400		//4A				最大充電電流，根據硬件耐受電流決定上限值，也不得超過電池最大充電電�?

#define bat_CHG_BATI_MaxAdjust  380		//3.8A				最大充電電流調�?建议值bat_CHG_BATI_Max-(100~200mA)
#define bat_CHG_DeltaBat_Imin  	4		//40mA				最小電池電流紋波，�?% bat_CHG_BATI_Max計算

/* unit 10mV  */	
#define PV_V_min  				300		//PV min 3V			光伏板最低充電電壓，以V_BAT_Max+0.8V計算
/************************************************/	
#define CHECK_OCP_CHG			1254	//7A				充電過流電流，截止充電電�?	//20 milliohm resistance�?0 Gain OPA,  Sample:ADC_DATA=OCP_I*0.02*21/2.4*1024
#define CHECK_OCP_DISCHG		5017	//4A				放電過流電流，截止放電電�?

/*  LIFEPO4 VBAT : 3.3k/3.3k */
//#define CHECK_V_END_DISCHG		2218	//2.5V
//#define CHECK_V_CC_CV			2901	//3.4V
//#define CHECK_V_ReCHG			2987	//3.5V
//#define CHECK_V_END_CHG			3114	//3.65V
#define CHECK_V_END_DISCHG		250	//2.5V
#define CHECK_V_CC_CV			340	//3.4V
#define CHECK_V_ReCHG			350	//3.5V
#define CHECK_V_END_CHG			365	//3.65V
#define CHECK_V_OVP				370	//3.65V
/* Vpv 3K:1K */
#define CHECK_MPPT_VOL_END		1280	//3V
#define CHECK_MPPT_VOL_CHG		1707	//4V
#define CHECK_MPPT_VOL_MAX		4095	//10V

/************* Vpv threshold  ******************/
#define threshold 		 212		//0.2V

///* BUCK PWM DUTY */
//#define DUTY_MAX 			190
//#define DUTY_MIN			10 


/* LOAD PWM DUTY */
#define LOAD_PWM_DUTY_MAX  	374		//95%
#define LOAD_PWM_DUTY_MIN  	38		//10%
#define LOAD_PWM_STEP1		115		//30%
#define LOAD_PWM_STEP2		230		//60%
#define LOAD_PWM_STEP3		307		//80%

/************* digital io  ******************/
#define DIG1_EN _pd5
#define DIG2_EN _pd6
#define DIG3_EN _pd7
#define DIGA _pd2
#define DIGB _pa7
#define DIGC _pd3
#define DIGD _pa3
#define DIGE _pb6
#define DIGF _pb4
#define DIGG _pb5
#define DIGDP _pa2

//#define DIG2_2.5mA ((0x00 << 5) || _sledc1)

#define display   {DIGA=0,DIGB=0,DIGC=0,DIGD=0,DIGE=0,DIGF=0,DIGG=1,DIGDP=0;}
#define display0  {DIGA=1,DIGB=1,DIGC=1,DIGD=1,DIGE=1,DIGF=1,DIGG=0,DIGDP=0;}
#define display1  {DIGA=0,DIGB=1,DIGC=1,DIGD=0,DIGE=0,DIGF=0,DIGG=0,DIGDP=0;}
#define display2  {DIGA=1,DIGB=1,DIGC=0,DIGD=1,DIGE=1,DIGF=0,DIGG=1,DIGDP=0;}
#define display3  {DIGA=1,DIGB=1,DIGC=1,DIGD=1,DIGE=0,DIGF=0,DIGG=1,DIGDP=0;}
#define display4  {DIGA=0,DIGB=1,DIGC=1,DIGD=0,DIGE=0,DIGF=1,DIGG=1,DIGDP=0;}
#define display5  {DIGA=1,DIGB=0,DIGC=1,DIGD=1,DIGE=0,DIGF=1,DIGG=1,DIGDP=0;}
#define display6  {DIGA=1,DIGB=0,DIGC=1,DIGD=1,DIGE=1,DIGF=1,DIGG=1,DIGDP=0;}
#define display7  {DIGA=1,DIGB=1,DIGC=1,DIGD=0,DIGE=0,DIGF=0,DIGG=0,DIGDP=0;}
#define display8  {DIGA=1,DIGB=1,DIGC=1,DIGD=1,DIGE=1,DIGF=1,DIGG=1,DIGDP=0;}
#define display9  {DIGA=1,DIGB=1,DIGC=1,DIGD=1,DIGE=0,DIGF=1,DIGG=1,DIGDP=0;}
#define displayE  {DIGA=1,DIGB=0,DIGC=0,DIGD=1,DIGE=1,DIGF=1,DIGG=1,DIGDP=0;}
#define displayH  {DIGA=0,DIGB=1,DIGC=1,DIGD=0,DIGE=1,DIGF=1,DIGG=1,DIGDP=0;}
#define displayF  {DIGA=1,DIGB=0,DIGC=0,DIGD=0,DIGE=1,DIGF=1,DIGG=1,DIGDP=0;}
#define displayN  {DIGA=1,DIGB=1,DIGC=1,DIGD=0,DIGE=1,DIGF=1,DIGG=0,DIGDP=0;}
#define noDisplay {DIGA=0,DIGB=0,DIGC=0,DIGD=0,DIGE=0,DIGF=0,DIGG=0,DIGDP=0;}

#define E 10
#define H 11
#define F 12
#define N 13
#define null 14

#define mode 4
#define debug 0
/************* key  ******************/
#define	key1_ioc 	_pbc4 
#define key2_ioc 	_pbc5
#define key1_iopull _pbpu4 
#define key2_iopull _pbpu5 
#define key1 	_pb4 
#define key2 	_pb5

/************* ad_channel ******************/		
#define channel_pv_voltage 		0x0A    // 0B00001010
#define channel_pv_isen    		0x0C	// 0B00001100
#define channel_bat_voltage 	0x09    // 0B00001001
#define channel_bat_isen 		0x0B	// 0B00001011
#define channel_load_isen 		0x0B	// 0B00001011
#define channel_ntc		 		0x00	// 0B00000000

/***********  ad  ***************/
//#define pv_vol_low_res	1	//	k
//#define pv_vol_up_res	3	//	k		
//#define bat_vol_low_res	4	//	k
//#define bat_vol_up_res	4	//	k
//#define pv_isen_res		50	//毫歐
//#define load_isen_res	140	//毫歐
//#define bat_isen_res	50	//毫歐
//#define ntc_up_res		10	//K
#define positive_phase		0
#define negative_phase		1

/*********** timer ***************/
#define timer_on_off 	_tb0on				//KEY & SEGMENT 		
#define pnmos_on_off 	_pton				//BUCK PWM
#define capture_on_off  _ct1on				//IR capture
#define	PIR_Scan_on_off _tb1on				//PIR scan
#define load_PWM_on_off _ct0on				//load pwm

/*********** MOS ***************/
/* load pwm marco define */
#define PWM_NMOS	 _pc3					//LOAD PWM 
#define PWM_NMOS_ENC _pcc3	
#define IO_MODE      {_pcs07 = 0; _pcs06 = 0;}
#define PWM_MODE 	 {_pcs07 = 1; _pcs06 = 1;}
/* charge switch macro define */
#define P_MOS0_EN   _pb7					//CHARGE SWITCH
#define P_MOS0_ENC  _pbc7			
/* buck pwm macro define */
#define P_MOS_EN   _pb0						//AX PB0 PMOS 
#define P_MOS_ENC  _pbc0
#define N_MOS_EN   _pb1						//CX PB1 NMOS 
#define N_MOS_ENC  _pbc1

/*********** pir ***************/
#define pir_state _pa0

/*********** ir ***************/
#define irPin	_pc4
#endif