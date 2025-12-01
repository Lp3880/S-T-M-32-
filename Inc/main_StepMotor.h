#ifndef __StepMotor_H__
#define __StepMotor_H__

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* 类型定义 ------------------------------------------------------------------*/
/* 宏定义 --------------------------------------------------------------------*/
#define Work     0//工作状态
#define Rest     1//休息状态
#define toWork   2//去工作状态
#define toRest   3//去休息状态
// 定义定时器预分频，定时器实际时钟频率为：72MHz/（DcMotor_TIMx_PRESCALER+1）

// 定义定时器周期，当定时器开始计数到DcMotor_TIMx_PERIOD值是更新定时器并生成对应事件和中断

/* 扩展变量 ------------------------------------------------------------------*/

/* 函数声明 ------------------------------------------------------------------*/

void main_STEPMotor(void);//步进电机运行控制主程序由主main调用
void while_STEPMotor(void);//步进电机控制主循环函数由主main调用


void X_Start(void);/*活动轴、运行速度、加速度*/
void Y_Start(void);/*活动轴、运行速度、加速度*/
void Z_Start(void);/*活动轴、运行速度、加速度*/

void R_Start_chutai(void);/*活动轴、运行速度、加速度*/
void R_Start_huigong(void);/*活动轴、运行速度、加速度*/

void X_Stop(void);//X轴停止
void Y_Stop(void);//Y轴停止
void Z_Stop(void);//Z轴停止

void R_Stop_chutai(void);//R轴出台停止
void R_Stop_huigong(void);//R轴回宫停止



#endif	/* __StepMotor_H__ */

