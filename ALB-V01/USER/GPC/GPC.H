#ifndef GPC_H_
#define	GPC_H_

#include 	"../CONFIG/CONFIG.h"


extern byte VDD_Value;
extern word BAT_data;
extern word VDD_voltage;
extern word VDD_keep_icnt;


void ADC_BAT_init();
void ADC_BAT_mea(void);		//²âÁ¿Êý¾Ý
void ADC_BAT_calcu();
void LVD_measure();
extern byte vdd_step;



#endif