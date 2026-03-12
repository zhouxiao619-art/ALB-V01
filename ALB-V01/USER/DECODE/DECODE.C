#include "DECODE.H"
#include "../CONFIG/CONFIG.H"
#include 	"../MOTOR/MOTOR.H"
#include "../KEYSCAN/KEYSCAN.H"
#include "../GPC/GPC.H"
#include "../LED/LED.H"

word RF_value;
word Low_icnt_timer;
byte Data_icnt;
byte Decode_flag;
word Reserve_timer_icnt;

word High_icnt_timer;
byte Decode_Step;

byte value_step;

word value_tmp2;
byte value_tmp;

void soft_decode()
{
	if(!IR_OVER)
	{
		if(start_flag == 0)
		{
			if((High_icnt_timer > _start_us_min) && (High_icnt_timer < _start_us_max))
			{
				start_flag = 1;
				Data_icnt = 0;
				RF_value = 0;
				Decode_Step = 1;
			}
		}
		else if((start_flag == 1) && (Data_icnt < 17))
		{
			if((Low_icnt_timer >= _num0_us_min) && (Low_icnt_timer <= _num0_us_max))
			{
				RF_value <<= 1;
				Data_icnt++;
			}
			else if((Low_icnt_timer >= _num1_us_min) && (Low_icnt_timer <= _num1_us_max))
			{
				RF_value <<= 1;
				RF_value |= 1;
				Data_icnt++;
			}
			else
			{
				start_flag = 0;
				Data_icnt = 0;
				Decode_Step = 0;
			}
		}
		if(Data_icnt == 17)
		{
			IR_OVER = 1;
			Data_icnt = 0;
			start_flag = 0;
			Decode_Step = 0;
		}
	}
}

void soft_count()
{
	if(Decode_Step == 0)
	{
		if(RF_DATA == 1)
		{
			High_icnt_timer++;
			if(Jump_flag)Jump_flag = 0; 	//Jump_flag
		}
		else
		{
			if(!Jump_flag)
			{
				Jump_flag = 1;
				soft_decode();
				High_icnt_timer = 0;
			}
		}
	}
	else if(Decode_Step == 1)
	{
		if(RF_DATA == 0)
		{
			Low_icnt_timer++;
			if(Jump_flag2)Jump_flag2 = 0; 	//Jump_flag
		}
		else
		{
			if(!Jump_flag2)
			{
				Jump_flag2 = 1;
				soft_decode();
				Low_icnt_timer = 0;
			}
		}
	}
}

void Decode_process()
{
	if(IR_OVER)
	{
		if(value_step == 0)
		{
			if(Reserve_timer_icnt == 0)
			{
				if(RF_value >= 0x5AA5)
				{
					RF_value = 0;
					value_step = 1;
				}
				else	value_step = 0;
			}
			
		}
		else if(value_step == 1)
		{
			if(Reserve_timer_icnt == 0)
			{
				if(RF_value >= 0xf0bb)
				{
					value_step = 0;
					flag_m1 = 0;
					Reserve_timer_icnt = 350;
					/*if(RF_value == 0xfebb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfdbb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfcbb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbbb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfabb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0bb)			
					{
						motor_level = 3;
						Motor_mode_m1 = 15;
					}		
					else if(RF_value == 0xfecc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfdcc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfccc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbcc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfacc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0cc)			
					{
						motor_level = 2;
						Motor_mode_m1 = 15;
					}						
				    else if(RF_value == 0xfedd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfddd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfcdd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbdd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfadd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0dd)			
					{
						motor_level = 1;
						Motor_mode_m1 = 15;
					}
						
					else if(RF_value == 0xfeee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfdee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfcee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfaee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0ee)			
					{
						motor_level = 0;
						Motor_mode_m1 = 15;
					}*/
					value_tmp2 = rf_value & 0x00ff;
					if(value_tmp2 == 0x00bb)		motor_level = 3;
					else if(value_tmp2 == 0x00cc)		motor_level = 2;
					else if(value_tmp2 == 0x00dd)		motor_level = 1;
					else if(value_tmp2 == 0x00ee)		motor_level = 0;
					value_tmp = rf_value >> 8;
					value_tmp |= 0xf0;
					Motor_mode_m1 = value_tmp ^ 0xff;
					motor_lever_set();
					if(RF_value == 0xffff)							
					{
						motor_level = 0;
						Motor_mode_m1 = 0;
						motor_m1_stop();
						led1 = 1;
					}
				}
				if(RF_value == 0x5AA5)
				{
					/*if(heat)
					{
						heat = 0;
						led2 = 0;
						if(!Motor_mode_m1&&!led1)	Power_down_flag = 0;
					}
					else
					{
						heat = 1;
						led2 = 1;
						rf_en = 0;
						Power_down_flag = 1;
					}*/
					//RF_value = 0;
					//value_step = 2;
					value_step = 0;
					Reserve_timer_icnt = 3500;
					if(heat)
					{
						heat = 0;
						led2 = 0;
						if(!led1)
						{
							if(!Motor_mode_m1) Power_down_flag = 0;
							if(flag_m1)		Power_down_flag = 0;
						}
					}
					else
					{
						heat = 1;
						led2 = 1;
						rf_en = 0;
						Power_down_flag = 1;
					}
				}
			}
		}
		/*else if(value_step == 2)
		{
			if(Reserve_timer_icnt == 0)
			{
				if(RF_value >= 0x5AA5)
				{
					RF_value = 0;
					value_step = 3;
				}
				else	value_step = 0;
			}
			
		}
		else if(value_step == 3)
		{
			if(Reserve_timer_icnt == 0)
			{
				if(RF_value >= 0x5AA5)
				{
					RF_value = 0;
					value_step = 4;
				}
				else	value_step = 0;
			}
			
		}*/
		/*else if(value_step == 4)
		{
			if(Reserve_timer_icnt == 0)
			{
				if(RF_value >= 0x5AA5)
				{
					RF_value = 0;
					value_step = 5;
				}
				else	value_step = 0;
			}
			
		}*/
		/*else if(value_step == 4)
		{
			if(Reserve_timer_icnt == 0)
			{
				if(RF_value >= 0x5AA5)
				{
					if(RF_value == 0x5AA5)
					{
						if(heat)
						{
							heat = 0;
							led2 = 0;
							if(!led1)
							{
								if(!Motor_mode_m1) Power_down_flag = 0;
								if(flag_m1)		Power_down_flag = 0;
							}
						}
						else
						{
							heat = 1;
							led2 = 1;
							rf_en = 0;
							Power_down_flag = 1;
						}
					}
					value_step = 0;
				}
			}
			
		}*/
		IR_OVER = 0;
	}
}

/*void Decode_process()
{
	if(IR_OVER)
	{
		if(Reserve_timer_icnt == 0)
		{
			if(RF_value >= 0xf0bb)
			{
				if(RF_value <= 0xfebb)
				{
					motor_level = 3;
					if(RF_value == 0xfebb)			
					{
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfdbb)			
					{
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfcbb)			
					{
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbbb)			
					{
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfabb)			
					{
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9bb)			
					{
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8bb)			
					{
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7bb)			
					{
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6bb)			
					{
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5bb)			
					{
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4bb)			
					{
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3bb)			
					{
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2bb)			
					{
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1bb)			
					{
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0bb)			
					{
						Motor_mode_m1 = 15;
					}
				}
				else if(RF_value <= 0xfecc)
				{
					motor_level = 2;
					if(RF_value == 0xfecc)			
					{
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfdcc)			
					{
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfccc)			
					{
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbcc)			
					{
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfacc)			
					{
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9cc)			
					{
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8cc)			
					{
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7cc)			
					{
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6cc)			
					{
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5cc)			
					{
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4cc)			
					{
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3cc)			
					{
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2cc)			
					{
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1cc)			
					{
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0cc)			
					{
						Motor_mode_m1 = 15;
					}
				}
				else if(RF_value <= 0xfedd)
				{
					motor_level = 1;
				    if(RF_value == 0xfedd)			
					{
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfddd)			
					{
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfcdd)			
					{
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbdd)			
					{
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfadd)			
					{
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9dd)			
					{
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8dd)			
					{
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7dd)			
					{
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6dd)			
					{
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5dd)			
					{
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4dd)			
					{
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3dd)			
					{
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2dd)			
					{
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1dd)			
					{
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0dd)			
					{
						Motor_mode_m1 = 15;
					}
				}
				else if(RF_value <= 0xfeee)
				{
					motor_level = 0;
					if(RF_value == 0xfeee)			
					{
						Motor_mode_m1 = 1;
					}
					else if(RF_value == 0xfdee)			
					{
						Motor_mode_m1 = 2;
					}
					else if(RF_value == 0xfcee)			
					{
						Motor_mode_m1 = 3;
					}
					else if(RF_value == 0xfbee)			
					{
						Motor_mode_m1 = 4;
					}
					else if(RF_value == 0xfaee)			
					{
						Motor_mode_m1 = 5;
					}
					else if(RF_value == 0xf9ee)			
					{
						Motor_mode_m1 = 6;
					}
					else if(RF_value == 0xf8ee)			
					{
						Motor_mode_m1 = 7;
					}
					else if(RF_value == 0xf7ee)			
					{
						Motor_mode_m1 = 8;
					}
					else if(RF_value == 0xf6ee)			
					{
						Motor_mode_m1 = 9;
					}
					else if(RF_value == 0xf5ee)			
					{
						Motor_mode_m1 = 10;
					}
					else if(RF_value == 0xf4ee)			
					{
						Motor_mode_m1 = 11;
					}
					else if(RF_value == 0xf3ee)			
					{
						Motor_mode_m1 = 12;
					}
					else if(RF_value == 0xf2ee)			
					{
						Motor_mode_m1 = 13;
					}
					else if(RF_value == 0xf1ee)			
					{
						Motor_mode_m1 = 14;
					}
					else if(RF_value == 0xf0ee)			
					{
						Motor_mode_m1 = 15;
					}
				}
				else if(RF_value == 0xffff)							
				{
					motor_level = 0;
					Motor_mode_m1 = 0;
					led1 = 1;
				}
				motor_lever_set();
			}
			if(RF_value == 0x5AA5)
			{
				if(heat)
				{
					heat = 0;
					led2 = 0;
					if(!Motor_mode_m1&&!led1)	Power_down_flag = 0;
				}
				else
				{
					heat = 1;
					led2 = 1;
					rf_en = 0;
					Power_down_flag = 1;
				}
			}
		}
		Reserve_timer_icnt = 500;
		IR_OVER = 0;
	}
}*/