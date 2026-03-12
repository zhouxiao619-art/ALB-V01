#include "MOTOR.H"
#include "../CONFIG/CONFIG.H"
#include "../KEYSCAN/KEYSCAN.H"
#include "../adc/adc.H"

word frequency_m1;
word set_frequency_m1;
word PWM_duty_m1;
byte Mode_count_m1;
byte PWM_count_m1;
byte Motor_mode_m1;
byte Bak_Motor_mode_m1;

word frequency_m2;
word set_frequency_m2;
word PWM_duty_m2;
byte Mode_count_m2;
byte PWM_count_m2;
byte Motor_mode_m2;
byte Bak_Motor_mode_m2;

bit m2_flag;
byte m2_loop;

word frequency_m3;
word set_frequency_m3;
word PWM_duty_m3;
byte Mode_count_m3;
byte PWM_count_m3;
byte Motor_mode_m3;
byte Bak_Motor_mode_m3;

bit m3_flag;
byte m3_loop;

word frequency_m5;
word set_frequency_m5;
word PWM_duty_m5;
byte Mode_count_m5;
byte PWM_count_m5;
byte Motor_mode_m5;
byte Bak_Motor_mode_m5;

void motor_m1_stop()
{
	PWM_duty_m1 = 0;
	MOTOR1 = 0;
	led3 = 0;
}

void motor_m2_stop()
{
	PWM_duty_m2 = 0;
	MOTOR2 = 0;
	led2 = 0;
}

void motor_m3_stop()
{
	PWM_duty_m3 = 0;
	MOTOR3 = 0;
	led2 = 0;
}

void motor_m5_stop()
{
	PWM_duty_m5 = 0;
	MOTOR5 = 0;
}

void M1_switch()									
{
	if(Motor_mode_m1 != Bak_Motor_mode_m1)
	{
		Bak_Motor_mode_m1 = Motor_mode_m1;		
		mode_count_m1 = 0;
		PWM_count_m1 = 0;
		frequency_m1 = 0;
		switch(Motor_mode_m1)
		{
			case 0:
					motor_m1_stop();
			break;
		  	case 1:
					set_frequency_m1 = 100;
					PWM_duty_m1 = 50;
			break;

		  	case 2:
					set_frequency_m1 = 100;
					PWM_duty_m1 = 79;
			break;

		  	case 3:
					set_frequency_m1 = 100;
					PWM_duty_m1 = 98;
			break;

			case 4:
					set_frequency_m1 = 2500;
					PWM_duty_m1 = 1250;
			break;

			case 12:
					set_frequency_m1 = 100;
					PWM_duty_m1 = 5;
			break;

			default:
			break;
		}
	}

	if(Motor_mode_m1 == 5)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 4;
			mode_count_m1 = 1;
			set_frequency_m1 = 5000;
			PWM_duty_m1 = 2500;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 1;
			mode_count_m1 = 0;
			set_frequency_m1 = 1280;
			PWM_duty_m1 = 640;
		}
	}

	if(Motor_mode_m1 == 6)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 5;
			mode_count_m1 = 1;
			set_frequency_m1 = 2436;
			PWM_duty_m1 = 1218;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 1;
			mode_count_m1 = 0;
			set_frequency_m1 = 28050;
			PWM_duty_m1 = 25712;
		}
	}

	if(Motor_mode_m1 == 7)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 100;
			mode_count_m1 = 1;
			set_frequency_m1 = 100;
			PWM_duty_m1 = 29;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 100;
			mode_count_m1 = 0;
			set_frequency_m1 = 100;
			PWM_duty_m1 = 59;
		}
	}

	if(Motor_mode_m1 == 8)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 1;
			mode_count_m1 = 1;
			set_frequency_m1 = 300;
			PWM_duty_m1 = 1;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 3;
			mode_count_m1 = 2;
			set_frequency_m1 = 100;
			PWM_duty_m1 = 1;
		}
		else if(mode_count_m1 == 2 && PWM_count_m1 == 0)
		{
			if(PWM_duty_m1 < 100)
			{
				PWM_duty_m1 += 1;
				PWM_count_m1 = 3;
			}
			else	mode_count_m1 = 0;
		}
	}

	if(Motor_mode_m1 == 9)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 16;
			mode_count_m1 = 1;
			set_frequency_m1 = 640;
			PWM_duty_m1 = 320;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 8;
			mode_count_m1 = 2;
			set_frequency_m1 = 1260;
			PWM_duty_m1 = 630;
		}
		else if(mode_count_m1 == 2 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 4;
			mode_count_m1 = 3;
			set_frequency_m1 = 5060;
			PWM_duty_m1 = 2530;
		}
		else if(mode_count_m1 == 3 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 2;
			mode_count_m1 = 0;
			set_frequency_m1 = 9720;
			PWM_duty_m1 = 4860;
		}
	}

	if(Motor_mode_m1 == 10)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 40;
			mode_count_m1 = 1;
			set_frequency_m1 = 100;
			PWM_duty_m1 = 60;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 1;
			mode_count_m1 = 2;
			set_frequency_m1 = 2000;
			PWM_duty_m1 = 1;
		}
		else if(mode_count_m1 == 2 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 1;
			mode_count_m1 = 0;
			set_frequency_m1 = 6000;
			PWM_duty_m1 = 4000;
		}
	}

	if(Motor_mode_m1 == 11)
	{
		if(mode_count_m1 == 0 && PWM_count_m1 == 0)
		{
			PWM_count_m1 = 1;
			mode_count_m1 = 1;
			set_frequency_m1 = 5000;
			PWM_duty_m1 = 5000;
		}
		else if(mode_count_m1 == 1 && PWM_count_m1 == 0)
		{
			Motor_mode_m1 = 0;
		}
	}
}

void m2_switch()									
{
	if(Motor_mode_m2 != Bak_Motor_mode_m2)
	{
		Bak_Motor_mode_m2 = Motor_mode_m2;		
		mode_count_m2 = 0;
		PWM_count_m2 = 0;
		frequency_m2 = 0;
		m2_loop = 0;
		switch(Motor_mode_m2)
		{
			case 0:
					motor_m2_stop();
			break;

		  	case 1:
					m2_flag = 1;
					set_frequency_m2 = 9000;
					PWM_duty_m2 = 5000;
			break;

		  	case 4:
					m2_flag = 1;
					set_frequency_m2 = 30000;
					PWM_duty_m2 = 20000;
			break;

			case 6:
					m2_flag = 1;
					set_frequency_m2 = 27500;
					PWM_duty_m2 = 20000;
			break;

			case 8:
					m2_flag = 1;
					set_frequency_m2 = 35000;
					PWM_duty_m2 = 30000;
			break;

			case 9:
					m2_flag = 1;
					set_frequency_m2 = 50000;
					PWM_duty_m2 = 40000;
			break;

			case 10:
					m2_flag = 1;
					set_frequency_m2 = 62000;
					PWM_duty_m2 = 50000;
			break;

			default:
			break;
		}
	}

	if(Motor_mode_m2 == 2)
	{
		if(mode_count_m2 == 0 && PWM_count_m2 == 0)
		{
			m2_flag = 1;
			PWM_count_m2 = 2;
			mode_count_m2 = 1;
			set_frequency_m2 = 6000;
			PWM_duty_m2 = 5000;
		}
		else if(mode_count_m2 == 1 && PWM_count_m2 == 0)
		{
			m2_flag = 0;
			PWM_count_m2 = 1;
			mode_count_m2 = 0;
			set_frequency_m2 = 6000;
			PWM_duty_m2 = 6000;
		}
	}

	if(Motor_mode_m2 == 3)
	{
		if(mode_count_m2 == 0 && PWM_count_m2 == 0)
		{
			m2_flag = 1;
			PWM_count_m2 = 3;
			mode_count_m2 = 1;
			set_frequency_m2 = 6000;
			PWM_duty_m2 = 5000;
		}
		else if(mode_count_m2 == 1 && PWM_count_m2 == 0)
		{
			m2_flag = 0;
			PWM_count_m2 = 1;
			mode_count_m2 = 0;
			set_frequency_m2 = 10000;
			PWM_duty_m2 = 10000;
		}
	}

	if(Motor_mode_m2 == 5)
	{
		if(mode_count_m2 == 0 && PWM_count_m2 == 0)
		{
			m2_flag = 1;
			PWM_count_m2 = 1;
			mode_count_m2 = 1;
			set_frequency_m2 = 11000;
			PWM_duty_m2 = 10000;
		}
		else if(mode_count_m2 == 1 && PWM_count_m2 == 0)
		{
			PWM_count_m2 = 1;
			set_frequency_m2 = 2000;
			PWM_duty_m2 = 1000;
			m2_loop++;
			if(m2_loop > 4) mode_count_m2 = 2;
			else			mode_count_m2 = 0;
		}
		else if(mode_count_m2 == 2 && PWM_count_m2 == 0)
		{
			m2_flag = 0;
			PWM_count_m2 = 1;
			mode_count_m2 = 0;
			set_frequency_m2 = 15000;
			PWM_duty_m2 = 15000;
		}
	}

	if(Motor_mode_m2 == 7)
	{
		if(mode_count_m2 == 0 && PWM_count_m2 == 0)
		{
			m2_flag = 1;
			PWM_count_m2 = 3;
			mode_count_m2 = 1;
			set_frequency_m2 = 6000;
			PWM_duty_m2 = 5000;
		}
		else if(mode_count_m2 == 1 && PWM_count_m2 == 0)
		{
			m2_flag = 0;
			PWM_count_m2 = 1;
			mode_count_m2 = 2;
			set_frequency_m2 = 10000;
			PWM_duty_m2 = 10000;
		}
		else if(mode_count_m2 == 2 && PWM_count_m2 == 0)
		{
			m2_flag = 1;
			PWM_count_m2 = 1;
			mode_count_m2 = 0;
			set_frequency_m2 = 30000;
			PWM_duty_m2 = 20000;
		}
	}
}

void m3_switch()									
{
	if(Motor_mode_m3 != Bak_Motor_mode_m3)
	{
		Bak_Motor_mode_m3 = Motor_mode_m3;		
		mode_count_m3 = 0;
		PWM_count_m3 = 0;
		frequency_m3 = 0;
		m3_loop = 0;
		switch(Motor_mode_m3)
		{
			case 0:
					motor_m3_stop();
			break;

		  	case 1:
					m3_flag = 0;
					set_frequency_m3 = 9000;
					PWM_duty_m3 = 5000;
			break;

		  	case 4:
					m3_flag = 0;
					set_frequency_m3 = 30000;
					PWM_duty_m3 = 20000;
			break;

			case 6:
					m3_flag = 0;
					set_frequency_m3 = 27500;
					PWM_duty_m3 = 20000;
			break;

			case 8:
					m3_flag = 0;
					set_frequency_m3 = 35000;
					PWM_duty_m3 = 30000;
			break;

			case 9:
					m3_flag = 0;
					set_frequency_m3 = 50000;
					PWM_duty_m3 = 40000;
			break;

			case 10:
					m3_flag = 0;
					set_frequency_m3 = 62000;
					PWM_duty_m3 = 50000;
			break;

			default:
			break;
		}
	}

	if(Motor_mode_m3 == 2)
	{
		if(mode_count_m3 == 0 && PWM_count_m3 == 0)
		{
			m3_flag = 0;
			PWM_count_m3 = 2;
			mode_count_m3 = 1;
			set_frequency_m3 = 6000;
			PWM_duty_m3 = 5000;
		}
		else if(mode_count_m3 == 1 && PWM_count_m3 == 0)
		{
			m3_flag = 1;
			PWM_count_m3 = 1;
			mode_count_m3 = 0;
			set_frequency_m3 = 6000;
			PWM_duty_m3 = 6000;
		}
	}

	if(Motor_mode_m3 == 3)
	{
		if(mode_count_m3 == 0 && PWM_count_m3 == 0)
		{
			m3_flag = 0;
			PWM_count_m3 = 3;
			mode_count_m3 = 1;
			set_frequency_m3 = 6000;
			PWM_duty_m3 = 5000;
		}
		else if(mode_count_m3 == 1 && PWM_count_m3 == 0)
		{
			m3_flag = 1;
			PWM_count_m3 = 1;
			mode_count_m3 = 0;
			set_frequency_m3 = 10000;
			PWM_duty_m3 = 10000;
		}
	}

	if(Motor_mode_m3 == 5)
	{
		if(mode_count_m3 == 0 && PWM_count_m3 == 0)
		{
			m3_flag = 0;
			PWM_count_m3 = 1;
			mode_count_m3 = 1;
			set_frequency_m3 = 11000;
			PWM_duty_m3 = 10000;
		}
		else if(mode_count_m3 == 1 && PWM_count_m3 == 0)
		{
			PWM_count_m3 = 1;
			set_frequency_m3 = 2000;
			PWM_duty_m3 = 1000;
			m3_loop++;
			if(m3_loop > 4) mode_count_m3 = 2;
			else			mode_count_m3 = 0;
		}
		else if(mode_count_m3 == 2 && PWM_count_m3 == 0)
		{
			m3_flag = 1;
			PWM_count_m3 = 1;
			mode_count_m3 = 0;
			set_frequency_m3 = 15000;
			PWM_duty_m3 = 15000;
		}
	}

	if(Motor_mode_m3 == 7)
	{
		if(mode_count_m3 == 0 && PWM_count_m3 == 0)
		{
			m3_flag = 0;
			PWM_count_m3 = 3;
			mode_count_m3 = 1;
			set_frequency_m3 = 6000;
			PWM_duty_m3 = 5000;
		}
		else if(mode_count_m3 == 1 && PWM_count_m3 == 0)
		{
			m3_flag = 1;
			PWM_count_m3 = 1;
			mode_count_m3 = 2;
			set_frequency_m3 = 10000;
			PWM_duty_m3 = 10000;
		}
		else if(mode_count_m3 == 2 && PWM_count_m3 == 0)
		{
			m3_flag = 0;
			PWM_count_m3 = 1;
			mode_count_m3 = 0;
			set_frequency_m3 = 30000;
			PWM_duty_m3 = 20000;
		}
	}

	if(Motor_mode_m3 == 11)
	{
		if(mode_count_m3 == 0 && PWM_count_m3 == 0)
		{m3_flag = 1;
			PWM_count_m3 = 1;
			mode_count_m3 = 1;
			set_frequency_m3 = 10000;
			PWM_duty_m3 = 10000;
		}
		else if(mode_count_m3 == 1 && PWM_count_m3 == 0)
		{
			Motor_mode_m3 = 0;
			Bak_Motor_mode_m3 = 0;
			Motor_m3_stop();
		}
	}
}

void m5_switch()									
{
	if(Motor_mode_m5 != Bak_Motor_mode_m5)
	{
		Bak_Motor_mode_m5 = Motor_mode_m5;		
		mode_count_m5 = 0;
		PWM_count_m5 = 0;
		frequency_m5 = 0;
		switch(Motor_mode_m5)
		{
			case 0:
					motor_m5_stop();
			break;
		  	case 1:
					set_frequency_m5 = 100;
					PWM_duty_m5 = 50;
			break;

		  	case 2:
					PWM_duty_m5 = 79;
			break;

		  	case 3:
					PWM_duty_m5 = 98;
			break;

			case 4:
					set_frequency_m5 = 2500;
					PWM_duty_m5 = 1250;
			break;

			default:
			break;
		}
	}

	if(Motor_mode_m5 == 5)
	{
		if(mode_count_m5 == 0 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 4;
			mode_count_m5 = 1;
			set_frequency_m5 = 5000;
			PWM_duty_m5 = 2500;
		}
		else if(mode_count_m5 == 1 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 1;
			mode_count_m5 = 0;
			set_frequency_m5 = 1280;
			PWM_duty_m5 = 640;
		}
	}

	if(Motor_mode_m5 == 6)
	{
		if(mode_count_m5 == 0 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 5;
			mode_count_m5 = 1;
			set_frequency_m5 = 2436;
			PWM_duty_m5 = 1218;
		}
		else if(mode_count_m5 == 1 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 1;
			mode_count_m5 = 0;
			set_frequency_m5 = 28050;
			PWM_duty_m5 = 25712;
		}
	}

	if(Motor_mode_m5 == 7)
	{
		if(mode_count_m5 == 0 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 100;
			mode_count_m5 = 1;
			set_frequency_m5 = 100;
			PWM_duty_m5 = 29;
		}
		else if(mode_count_m5 == 1 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 100;
			mode_count_m5 = 0;
			set_frequency_m5 = 100;
			PWM_duty_m5 = 59;
		}
	}

	if(Motor_mode_m5 == 8)
	{
		if(mode_count_m5 == 0 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 1;
			mode_count_m5 = 1;
			set_frequency_m5 = 300;
			PWM_duty_m5 = 1;
		}
		else if(mode_count_m5 == 1 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 3;
			mode_count_m5 = 2;
			set_frequency_m5 = 100;
			PWM_duty_m5 = 1;
		}
		else if(mode_count_m5 == 2 && PWM_count_m5 == 0)
		{
			if(PWM_duty_m5 < 100)
			{
				PWM_duty_m5 += 1;
				PWM_count_m5 = 3;
			}
			else	mode_count_m5 = 0;
		}
	}

	if(Motor_mode_m5 == 9)
	{
		if(mode_count_m5 == 0 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 16;
			mode_count_m5 = 1;
			set_frequency_m5 = 640;
			PWM_duty_m5 = 320;
		}
		else if(mode_count_m5 == 1 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 8;
			mode_count_m5 = 2;
			set_frequency_m5 = 1260;
			PWM_duty_m5 = 630;
		}
		else if(mode_count_m5 == 2 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 4;
			mode_count_m5 = 3;
			set_frequency_m5 = 5060;
			PWM_duty_m5 = 2530;
		}
		else if(mode_count_m5 == 3 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 2;
			mode_count_m5 = 0;
			set_frequency_m5 = 9720;
			PWM_duty_m5 = 4860;
		}
	}

	if(Motor_mode_m5 == 10)
	{
		if(mode_count_m5 == 0 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 40;
			mode_count_m5 = 1;
			set_frequency_m5 = 100;
			PWM_duty_m5 = 60;
		}
		else if(mode_count_m5 == 1 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 1;
			mode_count_m5 = 2;
			set_frequency_m5 = 2000;
			PWM_duty_m5 = 1;
		}
		else if(mode_count_m5 == 2 && PWM_count_m5 == 0)
		{
			PWM_count_m5 = 1;
			mode_count_m5 = 0;
			set_frequency_m5 = 6000;
			PWM_duty_m5 = 4000;
		}
	}
}