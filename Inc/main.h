/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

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

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RGB_R_Pin GPIO_PIN_13
#define RGB_R_GPIO_Port GPIOC
#define RGB_G_Pin GPIO_PIN_14
#define RGB_G_GPIO_Port GPIOC
#define RGB_B_Pin GPIO_PIN_15
#define RGB_B_GPIO_Port GPIOC
#define SPI1_CS_Pin GPIO_PIN_4
#define SPI1_CS_GPIO_Port GPIOA
#define TIM3_CH3_Pin GPIO_PIN_0
#define TIM3_CH3_GPIO_Port GPIOB
#define TIM3_CH4_Pin GPIO_PIN_1
#define TIM3_CH4_GPIO_Port GPIOB
#define Yedek_Pin_2_Pin GPIO_PIN_2
#define Yedek_Pin_2_GPIO_Port GPIOB
#define TIM2_CH3_Pin GPIO_PIN_10
#define TIM2_CH3_GPIO_Port GPIOB
#define TIM2_CH4_Pin GPIO_PIN_11
#define TIM2_CH4_GPIO_Port GPIOB
#define SPI2_CS_Pin GPIO_PIN_12
#define SPI2_CS_GPIO_Port GPIOB
#define Yedek_Pin_1_Pin GPIO_PIN_8
#define Yedek_Pin_1_GPIO_Port GPIOA
#define TIM2_CH1_Pin GPIO_PIN_15
#define TIM2_CH1_GPIO_Port GPIOA
#define TIM2_CH2_Pin GPIO_PIN_3
#define TIM2_CH2_GPIO_Port GPIOB
#define TIM3_CH1_Pin GPIO_PIN_4
#define TIM3_CH1_GPIO_Port GPIOB
#define TIM3_CH2_Pin GPIO_PIN_5
#define TIM3_CH2_GPIO_Port GPIOB
#define Yedek_Pin_3_Pin GPIO_PIN_8
#define Yedek_Pin_3_GPIO_Port GPIOB
#define Buzzer_Pin GPIO_PIN_9
#define Buzzer_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
