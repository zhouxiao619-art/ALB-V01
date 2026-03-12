#include "LED.H"
#include 	"../CONFIG/CONFIG.H"
#include 	"../MOTOR/MOTOR.H"
#include 	"../keyscan/keyscan.H"

bit BREATH_Switch;
BYTE BREATH_DUTY;
bit Add_sign;
byte BREATH_DUTY_temp;
word BREATH_time;			//300   6

BYTE LED_icnt;
BYTE LED_icnt2;
BYTE LED_icnt3;
BYTE LED_icnt4;

word LED_icnt_timer2;
word LED_icnt_timer3;
word LED_icnt_timer4;

void Led_start(byte LED_Flag_Temp)
{
	if(LED_Flag_Temp==4)
	{
		LED_icnt4 = 1;
		motor5= 0;
		LED_icnt_timer4 = 0;
	}
	else if(LED_Flag_Temp==2)
	{
		if(Motor_mode_m2)
		{
			led2= 0;
			
		}
		else	led2 = 1;
		LED_icnt2 = 1;
		LED_icnt_timer2 = 0;
	}
	else if(LED_Flag_Temp==3)
	{
		if(Motor_mode_m1)
		{
			led3= 0;
		motor1 = 0;	
		}
		else
		{led3 = 1;
			motor1 = 1;
		}
		LED_icnt3 = 1;
		LED_icnt_timer3 = 0;
	}
	else if(LED_Flag_Temp==1)
	{
		if(led1)
		{
			led1= 1;
			LED_icnt = 3;
		}
		else
		{
			led1 = 0;
			LED_icnt = 2;
		}
			
		LED_icnt_timer = 0;
	}
}

void Func_LED()
{
	if(LED_icnt)
	{
		if(LED_icnt_timer > 3000)
		{
			LED_icnt_timer = 0;
			LED_icnt--;
			$ led1 toggle;
		}
	}
	if(LED_icnt2)
	{
		if(LED_icnt_timer2 > 3000)
		{
			LED_icnt_timer2 = 0;
			LED_icnt2--;
			if(!led2)$ led2 toggle;
		}
	}
	if(LED_icnt3)
	{
		if(LED_icnt_timer3 > 3000)
		{
			LED_icnt_timer3 = 0;
			LED_icnt3--;
			if(!led3)$ led3 toggle;
		}
	}
	if(LED_icnt4)
	{
		if(LED_icnt_timer4 > 3000)
		{
			LED_icnt_timer4 = 0;
			LED_icnt4--;
			if(!motor5)$ motor5 toggle;
		}
	}
}


void BREATH_LIGHT_MOD(void)
{
	if(BREATH_Switch == 1)
	{
		if(LED_icnt_timer >= BREATH_time)
		{
			LED_icnt_timer = 0;
			BREATH_DUTY_temp++;
			if(Add_sign)
			{
				if(BREATH_DUTY_temp > 2)
				{
					BREATH_DUTY_temp = 0;
					BREATH_DUTY+=2;
				}
				if(BREATH_DUTY >= BREATH_time)
				{
					Add_sign = 0;
				}
			}
			else 
			{
				if(BREATH_DUTY_temp > 2)
				{
					BREATH_DUTY_temp = 0;
					BREATH_DUTY-=2;
				}
				if(BREATH_DUTY == 0)
				{
					Add_sign = 1;
				}
			}
		}

	 	if(LED_icnt_timer < BREATH_DUTY)
		{
			LED1 = 1;
		}
		else
		{
			LED1 = 0;
		}
	}
}