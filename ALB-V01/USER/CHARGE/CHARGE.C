#include 	"CHARGE.H"
#include 	"../CONFIG/CONFIG.H"
#include  	"../GPC/GPC.H"
#include  	"../KEYSCAN/KEYSCAN.H"
#include  	"../led/led.H"
#include  	"../motor/motor.H"

Byte CHARGE_STEP;
word vdd_count;

void CHARGE_MOD(void)
{
	if(CHARGE_STEP == 0) //充电检测
	{
		.delay 10000;
		if(CHARGE)
		{
			Close_Hardware();
			Motor_mode_m1 = 12;
			Power_down_flag = 0;	//充电玩成进入 省电模式
			CHARGE_STEP = 1;
			VDD_count = 0;
			Long_click = 0xFF;
			key_time = 0;
		}
	}

	if(CHARGE_STEP == 1)	//充电呼吸
	{
		if(!CHARGE_FULL)
		{
			if(VDD_count >= 10000)CHARGE_STEP = 2;
		}
		else VDD_count = 0;

		BREATH_Switch = 1;
		BREATH_time = 100;
	}

	if(CHARGE_STEP == 2)	//充满常亮
	{
		BREATH_Switch = 0;
		LED1 = 1;
	}

	if(!key_hall)
	{
		Motor_mode_m1 = 0;
		Bak_Motor_mode_m1 = 0;
		//shut_flag = 0;
		Motor_m1_stop();
	}
}