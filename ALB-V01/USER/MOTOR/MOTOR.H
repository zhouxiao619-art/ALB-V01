#ifndef MOTOR_H_
#define	MOTOR_H_

extern word frequency_m1;
extern word set_frequency_m1;
extern word PWM_duty_m1;
extern byte Mode_count_m1;
extern byte PWM_count_m1;
extern byte Motor_mode_m1;
extern byte Bak_Motor_mode_m1;

extern word frequency_m5;
extern word set_frequency_m5;
extern word PWM_duty_m5;
extern byte Mode_count_m5;
extern byte PWM_count_m5;
extern byte Motor_mode_m5;
extern byte Bak_Motor_mode_m5;

extern word frequency_m2;
extern word set_frequency_m2;
extern word PWM_duty_m2;
extern byte Mode_count_m2;
extern byte PWM_count_m2;
extern byte Motor_mode_m2;
extern byte Bak_Motor_mode_m2;

extern word frequency_m3;
extern word set_frequency_m3;
extern word PWM_duty_m3;
extern byte Mode_count_m3;
extern byte PWM_count_m3;
extern byte Motor_mode_m3;
extern byte Bak_Motor_mode_m3;

extern byte Motor_mode_m3_v;
extern byte Bak_Motor_mode_m3_v;

extern word m3_stop_t;

void M1_switch();
void Special_M1_pwm();
void Motor_m1_stop();
void Motor_m2_stop();
void Motor_m3_stop();
void Motor_m5_stop();

void M2_switch();
void M3_switch();
void M5_switch();

void m3_switch();
void motor_m3_stop();
void m3_positive();
void m3_negative();

void m3_v_switch();
void PWM_end();

extern bit m2_flag;
extern byte m2_loop;

extern bit m3_flag;
extern byte m3_loop;

#endif