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
#define I2C_SCL_Pin GPIO_PIN_8
#define I2C_SCL_GPIO_Port GPIOB
#define I2C_SDA_Pin GPIO_PIN_9
#define I2C_SDA_GPIO_Port GPIOB
#define CONTROL_Pin GPIO_PIN_15
#define CONTROL_GPIO_Port GPIOC
#define CONTROL_EXTI_IRQn EXTI4_15_IRQn
#define B5_MODE_Pin GPIO_PIN_1
#define B5_MODE_GPIO_Port GPIOA
#define B4_EN_Pin GPIO_PIN_2
#define B4_EN_GPIO_Port GPIOA
#define B4_MODE_Pin GPIO_PIN_3
#define B4_MODE_GPIO_Port GPIOA
#define B3_EN_Pin GPIO_PIN_4
#define B3_EN_GPIO_Port GPIOA
#define B3_MODE_Pin GPIO_PIN_5
#define B3_MODE_GPIO_Port GPIOA
#define B2_EN_Pin GPIO_PIN_6
#define B2_EN_GPIO_Port GPIOA
#define B2_MODE_Pin GPIO_PIN_7
#define B2_MODE_GPIO_Port GPIOA
#define B1_EN_Pin GPIO_PIN_8
#define B1_EN_GPIO_Port GPIOA
#define B1_MODE_Pin GPIO_PIN_11
#define B1_MODE_GPIO_Port GPIOA
#define VHIGH_Pin GPIO_PIN_12
#define VHIGH_GPIO_Port GPIOA
#define VLOW_Pin GPIO_PIN_6
#define VLOW_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

#define IO_EXP_I2C_ADDR               0x77
#define IO_EXP_PORT_0_ADDR            0x02
#define IO_EXP_PORT_1_ADDR            0x03
#define IO_EXP_PORT_0_CONF_ADDR       0x06
#define IO_EXP_PORT_1_CONF_ADDR       0x07
#define IO_EXP_PORT_0_BYPASS_MASK     0b00011111
#define IO_EXP_PORT_0_SSS_MASK        0b01100000 // Using 2 pins: 1 for SSS load switch, 1 for "DCDC EN" signal for proper SSS state logging
#define IO_EXP_PORT_1_BYPASS_MASK     0b00011111
#define IO_EXP_PORT_1_5B_EN_MASK      0b00100000

#define REACT_DEBUG                   1 // Whether to enable debug printing
#define NOT_ENOUGH_IO                 1 // Whether to use the IO expander B5_EN
#define USE_ADC                       1 // Whether to use ADC or supervisors

#define ADC_VHIGH_THRESH              2.6 	// 2.6
#define ADC_VLOW_THRESH               2.0   // 1.8 	// BIO: 2.0
#define ADC_SSS_ON_THRESH             2.2 	// 2.0  // BIO: 2.1
#define ADC_SSS_OFF_THRESH            1.8 	// 1.75 // BIO: 1.85
#define STEP_COOLDOWN 				  30 	// 30

#define ADC_PRINT_PERIOD_MS           1000

//#define EXPAND_BYPASS_LUT   EXPAND_BYPASS_LUT_0
//#define CONTRACT_BYPASS_LUT CONTRACT_BYPASS_LUT_0

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
