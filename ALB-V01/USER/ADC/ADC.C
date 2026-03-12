#include "ADC.H"
#include 	"../MOTOR/MOTOR.H"
#include 	"../LED/LED.H"
#include 	"../config/config.H"

//byte	data;//分辨率为8测得的ADC值
//word	data;//分辨率为12测得的ADC值
word AD_Value;
byte bak_Motor_mode_m1_s;
word ad_value_tmp;
byte ad_time;
byte ad_cnt;
bit over_current;
byte oc_step;
byte ad_cnt_tmp;
word oc_timer;

void	AD_init(void)//初始化
{
	//注：选择的通道需设置为输入，无上拉、下拉电阻、无数字输入使能；
	$ ADCC	Enable,AD_CALCULATE;	//启用ADC功能，通道选择（AD转换的输入信号）
						//启用：Enable；停用：Disable
						//通道选择：PB0, PB2, PB3, PB4, PB5, PB6, PB7, PA3, PA4, PA0, PC1, PC2
						//注：每个芯片的待测脚位不同，详情参考datasheet
	$ ADCM	12bit,/4;			//时钟源选择（系统时钟/X）
						//X有/1, /2, /4, /8, /16, /32, /64, /128
						//注：时钟源选择建议选用500K（/2）

	.delay 1000;		//延时1000us
						//注：时钟源选择其他时，延迟时间请参考datasheet
}

/*void AD_measure(void)//测量数据
{
	byte Icnt = 16;//测量16笔数据
	Eword	_Temp = 0;//16笔数据之和

	while(Icnt--)
	{
		//开始ADC转换
		AD_START = 1;		//开始ADC转换
		while(!AD_DONE)		//等待ADC转换结果
			NULL;
		//当AD_DONE高电位时读取ADC结果
		//注意：8位分辨率读取ADCR值，9~12为分辨率读取ADCRH和ADCRL
//		data = ADCR;		//将ADC的值赋给data
		AD_Value$1 = ADCRH;
		AD_Value$0 = ADCRL;
		AD_Value >>= 4;

		_Temp += AD_Value;
	}
	AD_Value = _Temp >> 4;//取平均值
}*/

void AD_func()
{
	AD_init();
	switch(Motor_mode_m1)		//设定各个模式的过流时间和过流值
	{
		case 0:
			ad_cnt_tmp = 255;
			ad_value_tmp = 4000;
		break;

		case 1:
			ad_cnt_tmp = 30;
			ad_value_tmp = 2000;
		break;

		case 2:
			ad_cnt_tmp = 30;
			ad_value_tmp = 2000;
		break;

		case 3:
			ad_cnt_tmp = 50;
			ad_value_tmp = 2000;
		break;

		default:
			ad_cnt_tmp = 255;
			ad_value_tmp = 4000;
		break;
	}
	if(ad_time > 100)			//10ms检测一次电流
	{
		ad_time = 0;
		//AD_measure();
		AD_START = 1;		//开始ADC转换
		while(!AD_DONE)		//等待ADC转换结果
			NULL;
		//当AD_DONE高电位时读取ADC结果
		//注意：8位分辨率读取ADCR值，9~12为分辨率读取ADCRH和ADCRL
//		data = ADCR;		//将ADC的值赋给data
		AD_Value = (ADCRH << 4) | (ADCRL & 0xf0) >> 4;
		if(AD_Value>ad_value_tmp)	ad_cnt++;
		else if(oc_step == 2)
		{
			ad_cnt = 0;
			over_current = 0;
			oc_step = 0;
		}
	}
	if(ad_cnt >= ad_cnt_tmp)
	{
		over_current = 1;		//检测次数达到阈值，过流
	}
	if(over_current)									//过流处理，原模式工作500停500	
	{
		if(!oc_step)
		{
			if(Motor_mode_m1)
			{
				bak_Motor_mode_m1_s = Motor_mode_m1;		//备份原模式
				oc_timer = 0;
				oc_step = 1;
			}
		}
		if(oc_step == 1)			
		{
			if(oc_timer > 5000)							//工作500ms
			{
				oc_timer = 0;
				Motor_mode_m1 = 0;
				oc_step = 2;
			}
		}
		if(oc_step == 2)
		{
			if(oc_timer > 5000)							//停500ms
			{
				oc_timer = 0;
				Motor_mode_m1 = bak_Motor_mode_m1_s;
				oc_step = 1;
			}
		}
	}
	else if(bak_Motor_mode_m1_s)					//非过流，恢复正常工作
	{
		Motor_mode_m1 = bak_Motor_mode_m1_s;
		Bak_Motor_mode_m1 = 0;
		bak_Motor_mode_m1_s = 0;
	}
}