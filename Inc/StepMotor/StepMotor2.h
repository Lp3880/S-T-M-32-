/**
  ******************************************************************************
  * 文件名程: main.c 
  * 作    者: 硬石嵌入式开发团队
  * 版    本: V1.0
  * 编写日期: 2018-11-01
  * 功    能: 步进电机基础控制程序-API
  ******************************************************************************
  * 说明：
  * 本例程配套硬石stm32开发板YS-H7Core和多功能扩展板使用。
  * 
  * 淘宝：
  * 论坛：http://www.ing10bbs.com
  * 版权归硬石嵌入式开发团队所有，请勿商用。
  ******************************************************************************
  */
#ifndef __SMOTOR2_TIM_H__
#define __SMOTOR2_TIM_H__

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"
#include "StepMotor/StepMotor.h"
/* 类型定义 ------------------------------------------------------------------*/

/* 宏定义 --------------------------------------------------------------------*/

/*********************** 步进电机控制定时器TIM参数定义 ************************/

#define SMOTOR2_TIMx                          TIM3
#define SMOTOR2_TIM_RCC_CLK_ENABLE()          __HAL_RCC_TIM3_CLK_ENABLE()
#define SMOTOR2_TIM_RCC_CLK_DISABLE()         __HAL_RCC_TIM3_CLK_DISABLE()
#define SMOTOR2_TIM_IRQn                      TIM3_IRQn//TIM3 global Interrupt  通用功能定时器使用全局中断   高级定时器有专用的捕获比较中断TIM1_CC_IRQn
#define SMOTOR2_TIM_IRQHandler                TIM3_IRQHandler//TIM1_CC_IRQHandler  通用定时器使用External Interrupts外部中断  高级定时器有专用的捕获比较中断通道

// 定义定时器预分频，定时器实际时钟频率为：72MHz/（STEPMOTOR_TIMx_PRESCALER+1）
#define SMOTOR2_TIM_PRESCALER               15  // 步进电机驱动器细分设置为：   16  细分

// 细分设置是在驱动器上设置的,这里只是为了能避免数据计算溢出才改预分频,
// 修改速度的同时也要修改预分频值

// 定义定时器周期，当定时器开始计数到SMOTOR1_TIM_PERIOD值是更新定时器并生成对应事
// 件和中断.定时器更新频率为：定时器频率/(SMOTOR1_TIM_PERIOD+1) Hz
#define SMOTOR2_TIM_PERIOD                    0xFFFF  
#define SMOTOR2_TIM_DEFAULT_PULSE             (SMOTOR2_TIM_PERIOD>>1)


/*  定义控制输出引脚 */
#define SMOTOR2_PUL_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE();
#define SMOTOR2_PUL_GPIO_PORT                 GPIOA
#define SMOTOR2_PUL_GPIO_PIN                  GPIO_PIN_6
//#define SMOTOR1_PUL_PIN_AF                    GPIO_AF3_TIM8 // 复用功能引脚
#define SMOTOR2_PUL_TIMx_CHANNELx             TIM_CHANNEL_1 
#define SMOTOR2_TIM_ACTIVE_CHANNELx           HAL_TIM_ACTIVE_CHANNEL_1//活动通道
#define SMOTOR2_DIR_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE();
#define SMOTOR2_DIR_GPIO_PORT                 GPIOA
#define SMOTOR2_DIR_GPIO_PIN                  GPIO_PIN_7
#define SMOTOR2_DIR_PIN_AF                    0 // default 

#define SMOTOR2_ENA_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOB_CLK_ENABLE();
#define SMOTOR2_ENA_GPIO_PORT                 GPIOB
#define SMOTOR2_ENA_GPIO_PIN                  GPIO_PIN_0
#define SMOTOR2_ENA_PIN_AF                    0 // default 

/* 电机方向和使能控制 */
#define SMOTOR2_DIR_FORWARE()                 HAL_GPIO_WritePin(\
                                                SMOTOR2_DIR_GPIO_PORT,\
                                                SMOTOR2_DIR_GPIO_PIN,\
                                                GPIO_PIN_SET)
#define SMOTOR2_DIR_REVERSAL()                HAL_GPIO_WritePin(\
                                                SMOTOR2_DIR_GPIO_PORT,\
                                                SMOTOR2_DIR_GPIO_PIN,\
                                                GPIO_PIN_RESET)


#define SMOTOR2_ENABLE()                      HAL_GPIO_WritePin(\
                                                SMOTOR2_ENA_GPIO_PORT,\
                                                SMOTOR2_ENA_GPIO_PIN,\
                                                GPIO_PIN_RESET)
#define SMOTOR2_DISABLE()                     HAL_GPIO_WritePin(\
                                                SMOTOR2_ENA_GPIO_PORT,\
                                                SMOTOR2_ENA_GPIO_PIN,\
                                                GPIO_PIN_SET)


/************************* 步进电机与驱动器参数宏定义 *************************/
#define SMOTOR2_STEPANGLE                     (1.8f) // 步距角
#define SMOTOR2_MICORSTEP                     (16U)  // 细分数
#define SMOTOR2_PULSEREV                      (uint32_t)( (360.0f/SMOTOR2_STEPANGLE)*SMOTOR2_MICORSTEP)
#define SMOTOR2_RATEDSPEED                    (2000U)// 额定转速 单位RPM


#define TIM_CLKSRC_FREQ                       (2e8)  // 时钟源频率 200,000,000Hz

/* 扩展变量 ------------------------------------------------------------------*/

extern TIM_HandleTypeDef htimx_SMotor2;
extern MotorObj_Typedef SMotor2;

/* 函数声明 ------------------------------------------------------------------*/

void SMOTOR2_TIMx_Init(void);

#endif	/* __SMOTOR_TIM_H__ */
/******************* (C) COPYRIGHT 2015-2020 硬石嵌入式开发团队 *****END OF FILE****/

