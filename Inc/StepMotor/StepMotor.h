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

//#include "stepMotor/stepMotor1.h"
/* 类型定义 ------------------------------------------------------------------*/
//电机轴定义  1、2、3、4、
#define SM1                            0 
#define SM2                            1
#define SM3                            2
#define SM4                            3
#define MOTORNUM                       4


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
  int8_t                     SMi;//电机编号  
  uint32_t	                 SMOTORx__TIMx_CHANNEL;//电机所属定时器通道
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
void SMOTOR_TIMx_Init(void);
void SMotor_Set_Dir(SpeedRampData_Typedef *SMotor, MotorDir_Typedef Dir);
void SMotor_Set_State(SpeedRampData_Typedef *SMotorx, MotorSta_Typedef Ena);
void STEPMOTOR_LSCMoveRel (uint16_t SMx,float step, float accel,float decel, float speed);
#endif	/* __SMOTOR_TIM_H__ */
/******************* (C) COPYRIGHT 2015-2020 硬石嵌入式开发团队 *****END OF FILE****/

