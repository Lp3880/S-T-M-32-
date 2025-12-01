#ifndef __PRT_KEY_H__
#define __PRT_KEY_H__

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"
/* 类型定义 --------------------------------------------------------------*/
typedef enum
{
		PRT_REV_OFF   = 0,
		PRT_REV_ON = 1,    //直流电机反转标识打开 光电开关碰到了纸张
}PRT_REV_ZT;

/* 宏定义 --------------------------------------------------------------------*/
//20190922  10:58  加光电反转指示开关定义B12
#define PRT_REV_RCC_CLK_ENABLE           __HAL_RCC_GPIOB_CLK_ENABLE
#define PRT_REV_GPIO_PIN                 GPIO_PIN_8
#define PRT_KREV_GPIO                    GPIOB
#define PRT_KREV_DOWN_LEVEL              1  /* 有遮挡，输出高电平；无遮挡，输出低电平。所以这里设置为1 */

/* 扩展变量 ------------------------------------------------------------------*/
/* 函数声明 ------------------------------------------------------------------*/
void PRT_GPIO_Init(void);
PRT_REV_ZT PRT_REV_StateRead(void);
#endif  // __PRT_KEY_H__

/*******************  北印盖章机项目研发团队 *****END OF FILE****/
