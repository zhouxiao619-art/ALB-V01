#include "GPC.H"
#include 	"../CHARGE/CHARGE.H"
#include 	"../config/config.H"
#include 	"../motor/motor.H"
//byte VDD_Value;
word BAT_data;

word VDD_voltage;
word VDD_keep_icnt;

byte vdd_step;

void	ADC_BAT_init(void)			//初始化
{
	//注：选择的通道需设置为输入，无上拉、下拉电阻、无数字输入使能；
//	PAC.0 = 0;
//	PAPH.0 = 0;
//	PAPL.0 = 0;			//无下拉的脚位不需要这条指令
//	PADIER = 0b1110_1000;//注：其他脚默认为1，需要关闭的请手动修改
//	$ PADIER 0b1110_1001;//上面语法错误可用这条替代
	$ ADCC	Enable,Bat_Value;	//启用ADC功能，通道选择（AD转换的输入信号）
						//启用：Enable；停用：Disable
						//通道选择：PB0, PB1, PB2, PB3, PB4, PB5, PB6, PB7,PA3, PA4, PA0
						//注：每个芯片的待测脚位不同，详情参考datasheet
	$ ADCM	/8;			//时钟源选择（系统时钟/X）
						//X有/1, /2, /4, /8, /16, /32, /64, /128
						//注：时钟源选择建议选用500K（/8）
						//参考高电压为VDD
	.delay 400*4;		//延时400us
						//注：时钟源选择其他时，延迟时间请参考datasheet
}

void ADC_BAT_mea(void)//测量数据
{
	ADC_BAT_init();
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
	//	data = ADCR;		//将ADC的值赋给data
		BAT_data$1 = ADCRH;
		BAT_data$0 = ADCRL;
		_Temp += BAT_data;
	}
	BAT_data = _Temp >> 4;//取平均值
}

DWORD	mul_t4;
WORD	mul_x2;
WORD	mul_y2;
void	Word_Mul_Word (void)
{	//	mul_t4[D]	=	mul_x2[W] * mul_y2[W]
	mul_t4$3	=	0;
	mul_t4$2	=	0;

	BYTE	cnt;
	cnt	=	16;
	do
	{
		mul_x2	>>=	1;
		if (CF)
		{
			mul_t4	+=	(mul_y2 << 16);
		}
		mul_t4	>>>=	1;
	} while (--cnt);
}

DWORD	div_src4;
WORD	div_val2, div_res2;
void	DWord_Div_Word (void)
{	//	div_src4[D] / div_val2[W]	=	div_src4[D] * div_val2[W] + div_res2[W]
	BYTE	div_cnt, div_tmp;
	div_cnt		=	0;
	div_res2	=	0;

	do
	{
		div_src4	<<=		1;
		div_res2	<<<=	1;
		div_tmp		<<<=	1;
		div_cnt++;
		A	=	(div_res2 - div_val2) >> 8;

		if (div_tmp.0 || ! CF)
		{
			div_res2$1	=	A;
			div_res2$0	-=	div_val2$0;
			div_src4.0	=	1;
		}
	} while (! div_cnt.5);
}

void	ADC_BAT_calcu(void)//数据计算
{
	ADC_BAT_mea();
	//PA4 = ADC * VDD / 0xFF（分辨率8的芯片）
	//PA4 = ADC * VDD / 0xFFF0（分辨率12的芯片）
	mul_x2 = BAT_data;
	mul_y2 = 500;//参考电压的100倍
	Word_Mul_Word();
	div_src4 = mul_t4;
//	div_val2 = 0xFF;//分辨率8为0xFF
	div_val2 = 0xFFF0;//分辨率12为0xFFF0
	DWord_Div_Word();
	VDD_voltage = div_src4;//测得的电压是实际电压100倍
	nop;
}


void LVD_measure()
{
	if(!vdd_step)
	{
		if(VDD_voltage < 330)				//低于6.8V闪烁
		{
			if(VDD_keep_icnt > 30000)
			{
				VDD_keep_icnt = 0;
				vdd_step = 1;
			}
		}
		else VDD_keep_icnt = 0;
	}
	else
	{
		if(VDD_voltage < 290)				//低于6V 关机			分压后1.8V
		{
			if(VDD_keep_icnt > 30000)
			{
				VDD_keep_icnt = 0;
				Power_down_flag = 0;
				if(!shut_flag)
				{
					Close_Hardware();
					shut_flag = 1;
					Motor_mode_m1 = 12;
				}
			}
		}
		else VDD_keep_icnt = 0;

		if(led_icnt_timer > 2000)	
		{
			led_icnt_timer = 0;
			$ led1 toggle;
		}
	}
	/*if(VDD_voltage < 185)				//低于6V 关机			分压后1.8V
	{
		if(VDD_keep_icnt > 30000)
		{
			VDD_keep_icnt = 0;
			Power_down_flag = 0;
		}
	}
	else VDD_keep_icnt = 0;*/
}