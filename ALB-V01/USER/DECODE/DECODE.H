#ifndef DECODE_H_
#define	DECODE_H_

#define start_flag	decode_flag.0
#define IR_OVER		decode_flag.1
#define Jump_flag	decode_flag.2
#define Jump_flag2	decode_flag.3

#define _start_us_min	15				
#define _start_us_max	19	
#define _num0_us_min	7
#define _num0_us_max	12
#define _num1_us_min	1
#define _num1_us_max	6

extern word RF_value;					//接收数据
extern byte Decode_flag;
extern word Reserve_timer_icnt;

void soft_count();
void decode_process();

#endif