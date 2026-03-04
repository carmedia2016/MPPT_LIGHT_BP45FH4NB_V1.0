#ifndef _VARIABLE_H__
#define _VARIABLE_H__

#include "BP45FH4NB.h"
#include "define.h"

extern volatile FLAG_Byte flag_workstage;
extern volatile FLAG_Byte flag_charge;
extern volatile FLAG_Byte flag_other;
extern volatile FLAG_Byte flag_other1;
extern volatile FLAG_Byte flag_other2;

extern struct digital3_display Digital3_display[6] ;

static volatile u16  num_load_isen 	__attribute__((at(0x192)));
//static volatile u16  num_pv_power __attribute__ ((at(0x194)));
static volatile u16  num_bat_power 	__attribute__((at(0x196))); 
static volatile u16  num_load_power __attribute__((at(0x198)));
static volatile u16  num_effi 		__attribute__((at(0x19a)));

/************   charge  *******************/
extern u8  charge_phase;
extern u8 BAT_Step;
extern u8 BAT_Count;
extern u8 DUTYL_BUFF;
extern u8 CHARGE_LOW_I;
extern u8 bat_I_lowdebouce;

/************   ir  *******************/
extern volatile unsigned char  irtime;
extern volatile unsigned char  irbitcnt;             
static volatile u8  IRcord[4] __attribute__((at(0x1a2))) ;
extern volatile unsigned char  irdata;

/************   work/discharge  *******************/
static volatile u8  stage_work __attribute__((at(0x1a6))) ;

/************   display  *******************/
static volatile u8 cnt_item __attribute__ ((at(0x180))) ;
static volatile u8 cnt_1s __attribute__ ((at(0x181))) ;
static volatile u8 cnt_10ms __attribute__ ((at(0x182))) ;
static volatile u8 cnt_100ms __attribute__ ((at(0x183))) ;
static volatile u8 cnt_pir_15s __attribute__ ((at(0x184))) ;
static volatile u8  cnt_4s __attribute__((at(0x1a9))) ;

/************   keyscan  *******************/
static volatile u8  key1_mode __attribute__((at(0x1a7))) ;
static volatile u8  key2_func __attribute__((at(0x1a8))) ;
/************   IR scan  *******************/
static volatile u8  irMasterMode __attribute__((at(0x1aa))) ;
static volatile u8  irSubMode    __attribute__((at(0x1ab))) ;


/************   init  *******************/

/************   time  *******************/

/************   adc  *******************/
extern u8 ad_ntc;
extern word ad_pv_vol;
extern word ad_pv_isen;
extern word ad_bat_vol;
extern word ad_bat_isen;
static volatile word  ad_load_isen __attribute__((at(0x1ac))) ;
static volatile word  ad_pv_vol_old __attribute__((at(0x1ae))) ;

/************   debounce  *******************/
extern byte debounce_pv_vol;
extern byte debounce_bat_vol;

/************   trim  *******************/
static volatile u8  trim_ocp0_positive __attribute__((at(0x19c))) ;
static volatile u8  trim_ocp0_negative __attribute__((at(0x19d))) ;
static volatile u8  trim_ocp1_negative __attribute__((at(0x19e))) ;
static volatile u8  trim_ocp1_positive __attribute__((at(0x19f))) ;
static volatile u8  offset_pv_isen __attribute__((at(0x1fe))) ;
static volatile u8  offset_bat_isen __attribute__((at(0x1fd))) ;

extern void pcData();
extern void Primary_Fun();
extern void ad_detect();
extern void charge_or_discharge();
extern void deal_data();
extern void ntc_detect();
extern void ir_process();
extern void func_charge();
extern void fun_HT8_mppt_chg_Config();
extern void func_display();
extern void func_keyscan();	
extern void func_init();
extern void stop_charge();
extern void stop_work();
extern void trim_ocp();
extern void func_deal_data(unsigned int);
extern void func_show_num(U8);
extern void func_work();

extern void pir_mode();

extern U16 ADC10Data(u8);
extern U16 ADCData(u8);
extern void  ocp_setting(u8);
extern void func_charge_init();
extern void func_charge_mppt();
extern void  trim_ocp();
extern void clr_all_ram();


#endif