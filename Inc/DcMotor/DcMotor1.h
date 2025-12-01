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
#ifndef __SMOTOR_TIM_H__
#define __SMOTOR_TIM_H__

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* 类型定义 ------------------------------------------------------------------*/

/* 电机方向定义 */
typedef enum 
{
  MOTOR_DIR_CW = 0,
  MOTOR_DIR_CCW
}MotorDir_Typedef;

/* 电机使能状态定义 */
typedef enum 
{
  MOTOR_ENABLE  = 0,
  MOTOR_DISABLE
}MotorSta_Typedef ;

/* 电机加减速曲线状态定义 */
typedef enum{
  STOP  = 0,   // 加减速曲线状态：停止
  ACCEL,       // 加减速曲线状态：加速阶段
  DECEL,       // 加减速曲线状态：减速阶段
  RUN,         // 加减速曲线状态：匀速阶段  
}MotorRunSta_Typedef;

/* 电机加减速参数类型定义 */
typedef struct {
// 加减速控制相关
__IO  MotorRunSta_Typedef    run_state ; // 电机转动状态
  int32_t                    decel_start;// 启动减速位置
  int32_t                    decel_val;  // 减速阶段步数
  int32_t                    min_delay;  // 最小脉冲周期(最大速度,即匀速段速度)
__IO  int32_t                step_delay; // 下个脉冲周期(时间间隔),启动时为加速度
__IO  int32_t                accel_count;// 加(减)速阶段步数计数值
                            
} SpeedRampData_Typedef;    
                            
/* 电机控制定义 */          
typedef struct{             
                            
  __IO MotorDir_Typedef      Dir;        // 电机转动方向记录
  __IO MotorSta_Typedef      State;      // 电机转动使能记录
  __IO uint32_t              Spd;        // 电机速度(RPM)单位是0.1RPM
                            
  /* 运动速度控制 */        
  SpeedRampData_Typedef      srd;        // speed ramp data
}MotorObj_Typedef;

/* 宏定义 --------------------------------------------------------------------*/

/*********************** 步进电机控制定时器TIM参数定义 ************************/

#define SMOTOR1_TIMx                          TIM3
#define SMOTOR1_TIM_RCC_CLK_ENABLE()          __HAL_RCC_TIM3_CLK_ENABLE()
#define SMOTOR1_TIM_RCC_CLK_DISABLE()         __HAL_RCC_TIM3_CLK_DISABLE()
#define SMOTOR1_TIM_IRQn                      TIM3_IRQn//TIM3 global Interrupt  通用功能定时器使用全局中断   高级定时器有专用的捕获比较中断TIM1_CC_IRQn
#define SMOTOR1_TIM_IRQHandler                TIM3_IRQHandler//TIM1_CC_IRQHandler  通用定时器使用External Interrupts外部中断  高级定时器有专用的捕获比较中断通道

// 定义定时器预分频，定时器实际时钟频率为：72MHz/（STEPMOTOR_TIMx_PRESCALER+1）
#define SMOTOR1_TIM_PRESCALER               15  // 步进电机驱动器细分设置为：   16  细分

// 细分设置是在驱动器上设置的,这里只是为了能避免数据计算溢出才改预分频,
// 修改速度的同时也要修改预分频值

// 定义定时器周期，当定时器开始计数到SMOTOR1_TIM_PERIOD值是更新定时器并生成对应事
// 件和中断.定时器更新频率为：定时器频率/(SMOTOR1_TIM_PERIOD+1) Hz
#define SMOTOR1_TIM_PERIOD                    0xFFFF  
#define SMOTOR1_TIM_DEFAULT_PULSE             (SMOTOR1_TIM_PERIOD>>1)


/*  定义控制输出引脚 */
#define SMOTOR1_PUL_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE();
#define SMOTOR1_PUL_GPIO_PORT                 GPIOA
#define SMOTOR1_PUL_GPIO_PIN                  GPIO_PIN_6
//#define SMOTOR1_PUL_PIN_AF                    GPIO_AF3_TIM8 // 复用功能引脚
#define SMOTOR1_PUL_TIMx_CHANNELx             TIM_CHANNEL_1 

#define SMOTOR1_DIR_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE();
#define SMOTOR1_DIR_GPIO_PORT                 GPIOA
#define SMOTOR1_DIR_GPIO_PIN                  GPIO_PIN_12
#define SMOTOR1_DIR_PIN_AF                    0 // default 

#define SMOTOR1_ENA_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOB_CLK_ENABLE();
#define SMOTOR1_ENA_GPIO_PORT                 GPIOB
#define SMOTOR1_ENA_GPIO_PIN                  GPIO_PIN_12
#define SMOTOR1_ENA_PIN_AF                    0 // default 

/* 电机方向和使能控制 */
#define SMOTOR1_DIR_FORWARE()                 HAL_GPIO_WritePin(\
                                                SMOTOR1_DIR_GPIO_PORT,\
                                                SMOTOR1_DIR_GPIO_PIN,\
                                                GPIO_PIN_SET)
#define SMOTOR1_DIR_REVERSAL()                HAL_GPIO_WritePin(\
                                                SMOTOR1_DIR_GPIO_PORT,\
                                                SMOTOR1_DIR_GPIO_PIN,\
                                                GPIO_PIN_RESET)


#define SMOTOR1_ENABLE()                      HAL_GPIO_WritePin(\
                                                SMOTOR1_ENA_GPIO_PORT,\
                                                SMOTOR1_ENA_GPIO_PIN,\
                                                GPIO_PIN_RESET)
#define SMOTOR1_DISABLE()                     HAL_GPIO_WritePin(\
                                                SMOTOR1_ENA_GPIO_PORT,\
                                                SMOTOR1_ENA_GPIO_PIN,\
                                                GPIO_PIN_SET)


/************************* 步进电机与驱动器参数宏定义 *************************/
#define SMOTOR1_STEPANGLE                     (1.8f) // 步距角
#define SMOTOR1_MICORSTEP                     (16U)  // 细分数
#define SMOTOR1_PULSEREV                      (uint32_t)( (360.0f/SMOTOR1_STEPANGLE)*SMOTOR1_MICORSTEP)
#define SMOTOR1_RATEDSPEED                    (2000U)// 额定转速 单位RPM


#define TIM_CLKSRC_FREQ                       (2e8)  // 时钟源频率 200,000,000Hz

/* 扩展变量 ------------------------------------------------------------------*/

extern TIM_HandleTypeDef htimx_SMotor1;
extern MotorObj_Typedef SMotor1;

/* 函数声明 ------------------------------------------------------------------*/

void SMOTOR1_TIMx_Init(void);
void SMotor_Set_Dir( MotorDir_Typedef Dir);
void SMotor_Set_State( MotorSta_Typedef Ena);

void STEPMOTOR_LSCMoveRel (float step, float accel,float decel, float speed);

#endif	/* __SMOTOR_TIM_H__ */
/******************* (C) COPYRIGHT 2015-2020 硬石嵌入式开发团队 *****END OF FILE****/

