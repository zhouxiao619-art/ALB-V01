#include "CONFIG.H"
#include 	"../MOTOR/MOTOR.H"
#include 	"../GPC/GPC.H"
#include 	"../led/led.H"
#include 	"../keyscan/keyscan.H"
				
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

byte Power_down_flag;
word LED_icnt_timer;
bit shut_flag;

void IO_init(void)
{
	PAPH   = 0b1100_1000;
	PAC    = 0b0000_0001;
	PA     = 0b1100_1000;
	PADIER = 0b1110_1001;

	PBPH   = 0b0010_0000;
	PBC    = 0b1100_1110;
	PB     = 0b0010_0000;
	PBDIER = 0b1111_1110;

	PCPH   = 0b0000_0010;
	PCC    = 0b0000_1101;
	PC     = 0b0000_0010;
	//PCDIER = 0b0000_1111;
	//PCDIER = 0b0000_1111;
}

void Close_Hardware()
{
	Motor_mode_m1 = 0;
	Bak_Motor_mode_m1 = 0;
	Motor_m1_stop();
	Motor_mode_m2 = 0;
	Bak_Motor_mode_m2 = 0;
	Motor_m2_stop();
	/*Motor_mode_m3 = 0;
	Bak_Motor_mode_m3 = 0;
	Motor_m3_stop();*/
	Motor_mode_m3 = 11;
	Motor_mode_m5 = 0;
	Bak_Motor_mode_m5 = 0;
	Motor_m5_stop();
	Motor_mode_m1_s = 0;
	Motor_mode_m2_s	= 0;
	Motor_mode_m3_s = 0;
	Motor_mode_m5_s = 0;
	motor4 = 0;
	BREATH_Switch = 0;
	led1 = 0;
	led2 = 0;
	LED3 = 0;
	led5 = 0;
	Long_click = 0;
	Long_click2 = 0;
	vdd_step = 0;
	heat_flag = 0;
	shut_flag = 1;
}