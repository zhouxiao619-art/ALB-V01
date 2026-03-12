#ifndef KEYSCAN_H_
#define	KEYSCAN_H_

//===================== key config ============================
#define SINGLE_KEY_TIME     100       // SINGLE_KEY_TIME*10us = 10MS
#define KEY_INTERVAL 		2500	  // KEY_INTERVAL*0.1us = 250mS

extern byte Long_click;
extern byte Long_click_bak;
extern word key_time;
extern word key_time2;
extern byte Long_click2;
extern byte Long_click_bak2;
extern word key_time3;
extern word key_time4;
extern byte key4_close_flag;
extern bit  m3_change_flag;
extern word m3_over_timer;

extern word Key_release_icnt3;
extern byte Key_cilk_icnt3;
extern word Key_release_icnt2;
extern byte Key_cilk_icnt2;
extern word Key_release_icnt4;
extern byte Key_cilk_icnt4;
extern dword heat_timer;
extern bit heat_flag;
void KEY_SCAN();
void heat_func();
extern byte Motor_mode_m5_s;
extern byte Motor_mode_m1_s;
extern byte Motor_mode_m2_s;
extern byte Motor_mode_m3_s;

#endif