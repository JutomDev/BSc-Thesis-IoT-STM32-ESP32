/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define B1_Pin GPIO_PIN_13
#define B1_GPIO_Port GPIOC
#define B1_EXTI_IRQn EXTI15_10_IRQn
#define FLAG_IHM_Pin GPIO_PIN_0
#define FLAG_IHM_GPIO_Port GPIOC
#define BUSY_IHM_Pin GPIO_PIN_1
#define BUSY_IHM_GPIO_Port GPIOC
#define ADC_PHOTO_Pin GPIO_PIN_2
#define ADC_PHOTO_GPIO_Port GPIOC
#define KEYB_HOR1_Pin GPIO_PIN_3
#define KEYB_HOR1_GPIO_Port GPIOC
#define ADC_POT_Pin GPIO_PIN_0
#define ADC_POT_GPIO_Port GPIOA
#define ADC_TERM_Pin GPIO_PIN_1
#define ADC_TERM_GPIO_Port GPIOA
#define USART_TX_Pin GPIO_PIN_2
#define USART_TX_GPIO_Port GPIOA
#define USART_RX_Pin GPIO_PIN_3
#define USART_RX_GPIO_Port GPIOA
#define MAG_DRDY_Pin GPIO_PIN_4
#define MAG_DRDY_GPIO_Port GPIOA
#define KEYB_HOR2_Pin GPIO_PIN_4
#define KEYB_HOR2_GPIO_Port GPIOC
#define KEYB_HOR3_Pin GPIO_PIN_5
#define KEYB_HOR3_GPIO_Port GPIOC
#define IKS_INT2_Pin GPIO_PIN_0
#define IKS_INT2_GPIO_Port GPIOB
#define KEYB_VER1_Pin GPIO_PIN_1
#define KEYB_VER1_GPIO_Port GPIOB
#define KEYB_VER2_Pin GPIO_PIN_2
#define KEYB_VER2_GPIO_Port GPIOB
#define LPS22_INT_Pin GPIO_PIN_10
#define LPS22_INT_GPIO_Port GPIOB
#define LPS22_INT_EXTI_IRQn EXTI15_10_IRQn
#define D5_C_Pin GPIO_PIN_12
#define D5_C_GPIO_Port GPIOB
#define D6_DP_Pin GPIO_PIN_13
#define D6_DP_GPIO_Port GPIOB
#define D7_G_Pin GPIO_PIN_14
#define D7_G_GPIO_Port GPIOB
#define DS18B20_Pin GPIO_PIN_15
#define DS18B20_GPIO_Port GPIOB
#define DISPLAY_1_Pin GPIO_PIN_6
#define DISPLAY_1_GPIO_Port GPIOC
#define DISPLAY_2_Pin GPIO_PIN_7
#define DISPLAY_2_GPIO_Port GPIOC
#define KEYB_HOR4_Pin GPIO_PIN_9
#define KEYB_HOR4_GPIO_Port GPIOC
#define IHM_RESET_Pin GPIO_PIN_8
#define IHM_RESET_GPIO_Port GPIOA
#define D0_D_Pin GPIO_PIN_9
#define D0_D_GPIO_Port GPIOA
#define IKS_INT1_Pin GPIO_PIN_10
#define IKS_INT1_GPIO_Port GPIOA
#define D1_E_Pin GPIO_PIN_11
#define D1_E_GPIO_Port GPIOA
#define D2_F_Pin GPIO_PIN_12
#define D2_F_GPIO_Port GPIOA
#define TMS_Pin GPIO_PIN_13
#define TMS_GPIO_Port GPIOA
#define TCK_Pin GPIO_PIN_14
#define TCK_GPIO_Port GPIOA
#define D3_A_Pin GPIO_PIN_15
#define D3_A_GPIO_Port GPIOA
#define DISPLAY_3_Pin GPIO_PIN_10
#define DISPLAY_3_GPIO_Port GPIOC
#define DISPLAY_4_Pin GPIO_PIN_11
#define DISPLAY_4_GPIO_Port GPIOC
#define D4_B_Pin GPIO_PIN_3
#define D4_B_GPIO_Port GPIOB
#define LSM6_INT2_Pin GPIO_PIN_4
#define LSM6_INT2_GPIO_Port GPIOB
#define LSM6_INT2_EXTI_IRQn EXTI4_IRQn
#define LSM6_INT1_Pin GPIO_PIN_5
#define LSM6_INT1_GPIO_Port GPIOB
#define LSM6_INT1_EXTI_IRQn EXTI9_5_IRQn
#define IHM_CS_Pin GPIO_PIN_6
#define IHM_CS_GPIO_Port GPIOB
#define KEYB_VER3_Pin GPIO_PIN_7
#define KEYB_VER3_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
