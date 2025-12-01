#ifndef __BSP_KEY_H__
#define __BSP_KEY_H__

/* 包含头文件 ----------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* 类型定义 --------------------------------------------------------------*/
typedef enum
{
  KEY_UP   = 1,
  KEY_DOWN = 0,
}KEYState_TypeDef;

//修改记录      20201026 根据新板子修改端口相关参数  板子编号：LAOBAI20201015

/* 宏定义 --------------------------------------------------------------------*/

#define KEY01_RCC_CLK_ENABLE        __HAL_RCC_GPIOB_CLK_ENABLE
#define KEY01_GPIO_PIN              GPIO_PIN_12   //开始按键
#define KEY01_GPIO                  GPIOB
#define KEY01_DOWN_LEVEL            KEY_DOWN

#define KEY02_RCC_CLK_ENABLE          __HAL_RCC_GPIOB_CLK_ENABLE
#define KEY02_GPIO_PIN                GPIO_PIN_13   //结束按键
#define KEY02_GPIO                    GPIOB
#define KEY02_DOWN_LEVEL              KEY_DOWN

#define KEY03_RCC_CLK_ENABLE           __HAL_RCC_GPIOB_CLK_ENABLE//
#define KEY03_GPIO_PIN                 GPIO_PIN_14   //上输纸开始键
#define KEY03_GPIO                     GPIOB
#define KEY03_DOWN_LEVEL               KEY_DOWN

#define KEY04_RCC_CLK_ENABLE              __HAL_RCC_GPIOB_CLK_ENABLE
#define KEY04_GPIO_PIN                    GPIO_PIN_15   //自定义按键1
#define KEY04_GPIO                        GPIOB
#define KEY04_DOWN_LEVEL                  KEY_DOWN



/* 扩展变量 ------------------------------------------------------------------*/
/* 函数声明 ------------------------------------------------------------------*/
void KEY_GPIO_Init(void);
KEYState_TypeDef KEY01_StateRead(void);
KEYState_TypeDef KEY02_StateRead(void);
KEYState_TypeDef KEY03_StateRead(void);
KEYState_TypeDef KEY04_StateRead(void);



#endif  // __BSP_KEY_H__


