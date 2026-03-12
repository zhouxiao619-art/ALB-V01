#ifndef CONFIG_H_
#define CONFIG_H_

/*============================================================================
							PFS123(SOP-20)
		charge_full		PB4-----------------PB3			led5
		key4			PB5-----------------PB2			motor5
		led2			PB6-----------------PB1			motor4
		led1			PB7-----------------PB0			Bat_Value
		motor2			PC2-----------------PC1			key_hall
						VDD-----------------GND
		motor3			PC3-----------------PC0			led3
		key1			PA7-----------------PA0			motor1				
		key2			PA6-----------------PA4			AD_CALCULATE
		CHARGE			PA5-----------------PA3			key3
==============================================================================*/

bit charge_full	: pb.4;
bit key4		: pb.5;
bit led2		: pb.6;
bit led1		: pb.7;
bit led5 		: pb.3;
bit motor5		: pb.2;
bit motor4		: pb.1;
bit bat_value	: pb.0;

bit motor3		: pc.2;
bit motor2		: pc.3;
bit	key_hall	: pc.1;
bit led3		: pc.0;

bit key1		: pa.7;
bit key2		: pa.6;
bit charge		: pa.5;
bit motor1		: pa.0;
bit ad_calculate: pa.4;
bit key3		: pa.3;


#define LED_ON	1
#define	LED_OFF	0

extern byte Power_down_flag;
extern word LED_icnt_timer;
//extern bit flag_start;
extern bit shut_flag;

void IO_init(void);
void Close_Hardware();

#endif