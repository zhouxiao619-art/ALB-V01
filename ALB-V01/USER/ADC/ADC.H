#ifndef ADC_H_
#define	ADC_H_

#include 	"../CONFIG/CONFIG.h"

extern word AD_Value;
extern word ad_t;
void	AD_init(void);
void AD_measure(void);
void ad_func();
extern bit over_c;
extern word ad_t2;
extern byte bak_Motor_mode_m2_s;
extern bit flag_oc;
extern byte ad_tmp;
extern word ad_time_tmp;
extern word ad_value_tmp;
extern word ad_time_tmp;
extern byte ad_time;
extern byte ad_cnt;
extern bit over_current;
extern byte oc_step;
extern byte ad_cnt_tmp;
extern word oc_timer;

#endif