#include "KEYSCAN.H"
#include 	"../CONFIG/CONFIG.H"
#include 	"../CHARGE/CHARGE.H"
#include 	"../MOTOR/MOTOR.H"
#include 	"../GPC/GPC.H"
#include 	"../led/led.H"
#include 	"../adc/adc.H"

word key_time;
byte Long_click;
byte Long_click_bak;
word key_time2;
byte Long_click2;
byte Long_click_bak2;
word key_time3;
word key_time4;

byte Key_cilk_icnt2;
word Key_release_icnt2;
byte Key_cilk_icnt3;
word Key_release_icnt3;
byte Key_cilk_icnt4;
word Key_release_icnt4;

byte Motor_mode_m5_s;
byte Motor_mode_m1_s;
byte Motor_mode_m2_s;
byte Motor_mode_m3_s;

bit heat_flag;
dword heat_timer;
byte heat_step;

void heat_func()
{
	if(heat_flag)
	{
		if(!heat_step)
		{
			if(heat_timer < 5 * 60 * 10000)
			{
				motor4 = 1;
			}
			else
			{
				heat_timer = 0;
				motor4 = 0;
				heat_step = 1;
			}
		}
		else
		{
			if(heat_timer > 2 * 60 * 10000)
			{
				heat_timer = 0;
				heat_step = 0;
			}
		}
	}
	else
	{
		heat_step = 0;
		motor4 = 0;
	}
}

void KEY_SCAN()
{
	if(KEY1)
	{
		if((key_time >= SINGLE_KEY_TIME) && (!Long_click))			
		{
			if(Power_down_flag)
			{
				if(heat_flag)
				{
					heat_flag = 0;
					led5 = 0;
					led1 = 1;
				}
				else
				{
					heat_flag = 1;
					led5 = 1;
					led1 = 0;
				}
			}
		}
		key_time = 0;
		Long_click = 0;
	}

	if(Long_click_bak != Long_click)		
	{
		if(Power_down_flag)
		{
			if(Long_click == 1)
			{
				if(!shut_flag)
				{
					Close_Hardware();
					shut_flag = 1;
					Motor_mode_m1 = 12;
				}
				led_start(1);
				Power_down_flag = 0;
				Long_click = 0xff;
				key_time = 0;
			}
		}
		else
		{
			if(Long_click == 1)			
			{
				Power_down_flag = 1;
				shut_flag = 0;
				BREATH_Switch = 0;
				Key_cilk_icnt2 = 0;
				Key_cilk_icnt3 = 0;
				Key_cilk_icnt4 = 0;
				Motor_mode_m1 = 11;
				led1 = 1;
				Long_click = 0xFF;
				key_time = 0;
			}
		}
		Long_click_bak = Long_click;
	}

	if(KEY2)
	{
		if(key_time2 > SINGLE_KEY_TIME && Long_click2 == 0)
		{
			Key_cilk_icnt2++;
			Key_release_icnt2 = KEY_INTERVAL;	
		}
		key_time2 = 0;
		Long_click2 = 0;
	}

	if(Key_cilk_icnt2 && (Key_release_icnt2 == 0)&&(Long_click2 == 0))
	{
		if(Key_cilk_icnt2 == 1)				
		{
			if(Power_down_flag)
			{
				if(!Motor_mode_m2_s)
				{
					led_start(2);
					if(Motor_mode_m2 < 10)	 	Motor_mode_m2++;
					else				 		Motor_mode_m2 = 1;
					if(Motor_mode_m3 < 10)	 	Motor_mode_m3++;
					else				 		Motor_mode_m3 = 1;
				}
				else
				{
					Motor_mode_m2 = Motor_mode_m2_s;
					Motor_mode_m2_s = 0;
					Motor_mode_m3 = Motor_mode_m3_s;
					Motor_mode_m3_s = 0;
				}
			}
		}
		else if(Key_cilk_icnt2 == 2)		
		{
			if(Power_down_flag)
			{
				if(!Motor_mode_m2_s)
				{
					Motor_mode_m2_s = Motor_mode_m2;
					Motor_mode_m2	= 0;
					Motor_mode_m3_s = Motor_mode_m3;
					Motor_mode_m3	= 0;
				}
			}
		}
		key_time2 = 0;
		Key_cilk_icnt2 = 0;
	}

	if(Long_click_bak2 != Long_click2)		
	{
		if(Power_down_flag)
		{
			if(Long_click == 1)
			{

				Long_click2 = 0xff;
				key_time2 = 0;
			}
		}
		else
		{
			if(Long_click == 1)			
			{

				Long_click2 = 0xFF;
				key_time2 = 0;
			}
		}
		Long_click_bak2 = Long_click2;
	}

	if(KEY3)
	{
		if(key_time3 > SINGLE_KEY_TIME)
		{
			Key_cilk_icnt3++;
			Key_release_icnt3 = KEY_INTERVAL;	
		}
		key_time3 = 0;
	}

	if(Key_cilk_icnt3 && (Key_release_icnt3 == 0))
	{
		if(Key_cilk_icnt3 == 1)				
		{
			if(Power_down_flag)
			{
				//if(!over_current)
				{
					if(!Motor_mode_m1_s)
					{
						led_start(3);
						if(Motor_mode_m1 < 10)	 	Motor_mode_m1++;
						else				 		Motor_mode_m1 = 1;
					}
					else
					{
						Motor_mode_m1 = Motor_mode_m1_s;
						Motor_mode_m1_s = 0;
					}
				}
			}
		}
		else if(Key_cilk_icnt3 == 2)		
		{
			if(Power_down_flag)
			{
				//if(!over_current)
				{
					if(!Motor_mode_m1_s)
					{
						Motor_mode_m1_s = Motor_mode_m1;
						Motor_mode_m1	= 0;
					}
				}
			}
		}
		key_time3 = 0;
		Key_cilk_icnt3 = 0;
	}

	if(KEY4)
	{
		if(key_time4 > SINGLE_KEY_TIME)
		{
			Key_cilk_icnt4++;
			Key_release_icnt4 = KEY_INTERVAL;	
		}
		key_time4 = 0;
	}

	if(Key_cilk_icnt4 && (Key_release_icnt4 == 0))
	{
		if(Key_cilk_icnt4 == 1)				
		{
			if(Power_down_flag)
			{
				if(!Motor_mode_m5_s)
				{
					//led_start(4);
					if(Motor_mode_m5 < 10)	 	Motor_mode_m5++;
					else				 		Motor_mode_m5 = 1;
				}
				else
				{
					Motor_mode_m5 = Motor_mode_m5_s;
					Motor_mode_m5_s = 0;
				}
			}
		}
		else if(Key_cilk_icnt4 == 2)		
		{
			if(Power_down_flag)
			{
				if(!Motor_mode_m5_s)
				{
					Motor_mode_m5_s = Motor_mode_m5;
					Motor_mode_m5	= 0;
				}
			}
		}
		key_time4 = 0;
		Key_cilk_icnt4 = 0;
	}
}