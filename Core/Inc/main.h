/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2022 STMicroelectronics.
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
#include "stm32g0xx_hal.h"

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
#define GPIO_OUT_1_Pin GPIO_PIN_0
#define GPIO_OUT_1_GPIO_Port GPIOA
#define BLE_Power_Pin GPIO_PIN_1
#define BLE_Power_GPIO_Port GPIOA
#define INS_DETECT_IN_Pin GPIO_PIN_4
#define INS_DETECT_IN_GPIO_Port GPIOA
#define M_TS1_Pin GPIO_PIN_5
#define M_TS1_GPIO_Port GPIOA
#define M_TS2_Pin GPIO_PIN_6
#define M_TS2_GPIO_Port GPIOA
#define M_TS3_Pin GPIO_PIN_7
#define M_TS3_GPIO_Port GPIOA
#define TL_Ref_Volt_Pin GPIO_PIN_2
#define TL_Ref_Volt_GPIO_Port GPIOB
#define BUZZER_Pin GPIO_PIN_10
#define BUZZER_GPIO_Port GPIOB
#define CHG_DETECT_Pin GPIO_PIN_11
#define CHG_DETECT_GPIO_Port GPIOB
#define CHG_DETECT_EXTI_IRQn EXTI4_15_IRQn
#define IGNITION_1_Pin GPIO_PIN_12
#define IGNITION_1_GPIO_Port GPIOB
#define IGNITION_1_EXTI_IRQn EXTI4_15_IRQn
#define SPI2_CS_Pin GPIO_PIN_8
#define SPI2_CS_GPIO_Port GPIOA
#define EEPROM_HOLD_Pin GPIO_PIN_9
#define EEPROM_HOLD_GPIO_Port GPIOA
#define EEPROM_WP_Pin GPIO_PIN_6
#define EEPROM_WP_GPIO_Port GPIOC
#define BQ_RST_IN_Pin GPIO_PIN_7
#define BQ_RST_IN_GPIO_Port GPIOC
#define INS_DETECT_S2_Pin GPIO_PIN_10
#define INS_DETECT_S2_GPIO_Port GPIOA
#define INS_DETECT_S1_Pin GPIO_PIN_11
#define INS_DETECT_S1_GPIO_Port GPIOA
#define LDO_Control_Pin GPIO_PIN_12
#define LDO_Control_GPIO_Port GPIOA
#define BQ_RST_SHTDWN_Pin GPIO_PIN_15
#define BQ_RST_SHTDWN_GPIO_Port GPIOA
#define DFETOFF_Pin GPIO_PIN_0
#define DFETOFF_GPIO_Port GPIOD
#define PF_LED_Pin GPIO_PIN_3
#define PF_LED_GPIO_Port GPIOB
#define SF_LED_Pin GPIO_PIN_4
#define SF_LED_GPIO_Port GPIOB
#define HEART_BEAT_LED_Pin GPIO_PIN_5
#define HEART_BEAT_LED_GPIO_Port GPIOB
#define EXT_12V_5V_Control_Pin GPIO_PIN_6
#define EXT_12V_5V_Control_GPIO_Port GPIOB
#define ALERT_Pin GPIO_PIN_9
#define ALERT_GPIO_Port GPIOB
#define ALERT_EXTI_IRQn EXTI4_15_IRQn
/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
