#include "BP45FH4NB.h"
#include "variable.h"
#include "define.h"


volatile FLAG_Byte flag_workstage;
volatile FLAG_Byte flag_charge;
volatile FLAG_Byte flag_other;
volatile FLAG_Byte flag_other1;
volatile FLAG_Byte flag_other2;

struct digital3_display Digital3_display[6];


/************   charge  *******************/
u8 	charge_phase;
u8 BAT_Step=0;
u8 BAT_Count=0;
u8 DUTYL_BUFF=0;
u8 CHARGE_LOW_I=0;


/************   ir  *******************/
volatile unsigned char  irtime;
volatile unsigned char  irbitcnt=0;                        
volatile unsigned char  irdata=0;	

/************   adc  *******************/
word ad_pv_vol; 
word ad_pv_isen;
word ad_bat_vol;
word ad_bat_isen;
u8 ad_ntc;
u8 bat_I_lowdebouce;
/************   debounce  *******************/
byte debounce_pv_vol;
byte debounce_bat_vol;

