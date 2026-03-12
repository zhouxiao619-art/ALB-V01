#include	"extern.h"
#include "./USER/CONFIG/CONFIG.H"
#include "./USER/SLEEP/SLEEP.H"
#include "./USER/CHARGE/CHARGE.H"
#include "./USER/ISR/ISR.H"
#include "./USER/KEYSCAN/KEYSCAN.H"
#include "./USER/MOTOR/MOTOR.H"
#include "./USER/GPC/GPC.H"
#include "./USER/led/led.H"
#include "./USER/adc/adc.H"

dword wait_timer;

void	FPPA0 (void)
{
	.ADJUST_IC	SYSCLK=IHRC/8, Init_RAM;	
	IO_init();
	nop;
	Timer16_Init();
	//AD_init();
	machine = 1;

	while(1)
	{
		m1_switch();
		m3_switch();
		if(!CHARGE)
		{
			KEY_SCAN();
			CHARGE_STEP = 0;
			Func_LED();
			if(Power_down_flag)
			{
				/*ADC_BAT_calcu();
				LVD_measure();*/
				if(machine)
				{
					ADC_BAT_calcu();
					LVD_measure();
				}
				if(Motor_mode_m1 < 11)AD_func();
				m2_switch();
				m5_switch();
				heat_func();
				if(wait_timer > 5 * 60 * 10000) Power_down_flag = 0;
			}
			else
			{
				if((Sleep_delay == 0) && (key_time == 0) && (!led_icnt))
				{
					/*if(!shut_flag)
					{
						Close_Hardware();
						shut_flag = 1;
						Motor_mode_m1 = 12;
					}*/
						Long_click = 0;
					BREATH_Switch = 0;
					led1 = 0;
					if(!key_hall && !Motor_mode_m3 && !charge)
					{
						Motor_mode_m1 = 0;
						Bak_Motor_mode_m1 = 0;
						Motor_m1_stop();
						shut_flag = 0;
						Power_down();
					}
					if(shut_flag == 0 && !key_time && !charge)
						Power_down();
				}
			}
		}
		else CHARGE_MOD();				
	}
}

void	Interrupt (void)
{
	pushaf;

	if (Intrq.T16)
	{	
		STT16	Reload_T16;
		Intrq.T16 = 0;

		if(PWM_duty_m1)
		{
			if(frequency_m1 >= set_frequency_m1)
			{
				frequency_m1 = 0;
				if(PWM_count_m1)PWM_count_m1--;
			}
		 	else frequency_m1++;

		 	if(frequency_m1 <= PWM_duty_m1)
			{
				//if(!led_icnt3)
				{
					MOTOR1 = 1;
					if(Motor_mode_m1 != 11 && Motor_mode_m1 != 0 && Motor_mode_m1 != 12 && !led_icnt3)led3 = 1;
				}
			}
			else 
			{
				//if(!led_icnt3)
				{
					MOTOR1 = 0;
					if(Motor_mode_m1 != 11 && Motor_mode_m1 != 0 && Motor_mode_m1 != 12 && !led_icnt3)led3 = 0;
				}
			}
		}

		if(PWM_duty_m2)
		{
			if(frequency_m2 >= set_frequency_m2)
			{
				frequency_m2 = 0;
				if(PWM_count_m2)PWM_count_m2--;
			}
		 	else frequency_m2++;

		 	if(frequency_m2 <= PWM_duty_m2)
			{
				//if(!LED_icnt2)
				{
					if(m2_flag)
					{
						motor2 = 1;
						if(!LED_icnt2)led2 = 1;
					}
					else
					{
						motor2 = 0;
						if(!LED_icnt2)led2 = 0;
					}
				}
			}
			else 
			{
				//if(!LED_icnt2)
				{
					if(m2_flag)	
					{
						motor2 = 0;
						if(!LED_icnt2)led2 = 0;
					}
					else
					{
						motor2 = 1;
						if(!LED_icnt2)led2 = 1;
					}
				}
			}
		}

		if(PWM_duty_m3)
		{
			if(frequency_m3 >= set_frequency_m3)
			{
				frequency_m3 = 0;
				if(PWM_count_m3)PWM_count_m3--;
			}
		 	else frequency_m3++;

		 	if(frequency_m3 <= PWM_duty_m3)
			{
				if(!LED_icnt2)
				{
					if(m3_flag)	motor3 = 1;
					else		motor3 = 0;
				}
				else motor3 = 1;
			}
			else 
			{
				if(!LED_icnt2)
				{
					if(m3_flag)	motor3 = 0;
					else		motor3 = 1;
				}
				else motor3 = 1;
			}
		}

		if(PWM_duty_m5)
		{
			if(frequency_m5 >= set_frequency_m5)
			{
				frequency_m5 = 0;
				if(PWM_count_m5)PWM_count_m5--;
			}
		 	else frequency_m5++;

		 	if(frequency_m5 <= PWM_duty_m5)
			{
				if(!LED_icnt4)	MOTOR5 = 1;
			}
			else 
			{
				if(!LED_icnt4)	MOTOR5 = 0; 
			}
		}

		if(!charge)
		{
			if(!KEY1 && !Long_click)
			{
				key_time++;
				if(key_time >= 20000 )Long_click = 1;
				if(Power_down_flag == 0)Sleep_Delay = 200;
			}
			if(!KEY2 && !Long_click2)
			{
				key_time2++;
				if(key_time2 >= 20000 )Long_click2 = 1;
			}
			else
			{
				if(Key_release_icnt2)Key_release_icnt2--;
			}
			if(!key3)	key_time3++;
			else
			{
				if(Key_release_icnt3)Key_release_icnt3--;
			}
			if(!key4)	key_time4++;
			else
			{
				if(Key_release_icnt4)Key_release_icnt4--;
			}
		}

		if(Sleep_delay)Sleep_delay--;
		vdd_count++;
		VDD_keep_icnt++;
		LED_icnt_timer++;
		if(heat_flag)	heat_timer++;
		else			heat_timer = 0;
		LED_icnt_timer2++;
		LED_icnt_timer3++;
		LED_icnt_timer4++;
		if(!Motor_mode_m1&&!Motor_mode_m2&&!Motor_mode_m3&&!Motor_mode_m5&&Power_down_flag)	wait_timer++;
		else	wait_timer = 0;
		ad_time++;
		oc_timer++;
		BREATH_LIGHT_MOD();
	}
	popaf;
}