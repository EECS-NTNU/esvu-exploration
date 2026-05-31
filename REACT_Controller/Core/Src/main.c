/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "caps.h"
#include "SEGGER_RTT.h"
#include "io_exp.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

#if REACT_DEBUG != 1
// Disable RTT printing if not debugging
#define SEGGER_RTT_printf(...)
#define SEGGER_RTT_Init()
#endif

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c1;

LPTIM_HandleTypeDef hlptim1;

/* USER CODE BEGIN PV */
volatile uint8_t g_time_since_adc_print_ms = 0;
uint8_t SSS_Active = 0;
uint8_t SSS_Shutdown_Debounce = 0;
uint8_t Drain_Stage = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_LPTIM1_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

CapBank bank1 = (CapBank) {
    .bankNum = 1,
    .enPort = B1_EN_GPIO_Port,
    .enMask = B1_EN_Pin,
    .modePort = B1_MODE_GPIO_Port,
    .modeMask = B1_MODE_Pin
};

CapBank bank2 = (CapBank) {
    .bankNum = 2,
    .enPort = B2_EN_GPIO_Port,
    .enMask = B2_EN_Pin,
    .modePort = B2_MODE_GPIO_Port,
    .modeMask = B2_MODE_Pin
};

CapBank bank3 = (CapBank) {
    .bankNum = 3,
    .enPort = B3_EN_GPIO_Port,
    .enMask = B3_EN_Pin,
    .modePort = B3_MODE_GPIO_Port,
    .modeMask = B3_MODE_Pin
};

CapBank bank4 = (CapBank) {
    .bankNum = 4,
    .enPort = B4_EN_GPIO_Port,
    .enMask = B4_EN_Pin,
    .modePort = B4_MODE_GPIO_Port,
    .modeMask = B4_MODE_Pin
};

CapBank bank5 = (CapBank) {
    .bankNum = 5,
#if NOT_ENOUGH_IO == 0
    .enPort = B5_EN_GPIO_Port,
    .enMask = B5_EN_Pin,
#endif
    .modePort = B5_MODE_GPIO_Port,
    .modeMask = B5_MODE_Pin
};

size_t bankState = 0;
size_t minBankState = 0;

// Array of pointers to all cap banks
// Organize banks from smallest to largest here!!!
CapBank* cbpArray[] = {&bank1, &bank2, &bank3, &bank4, &bank5};

int stepCooldown = 0;

/**
 * @brief Increases capacitance by smallest available step
 *
 * @retval 1 on success, 0 on failure
 */
uint8_t step_cap_up(){
	set_bypass_expand(11); 	// Deactivate bypasses
	size_t i;
	for (i = 0; i < sizeof(cbpArray) / sizeof(cbpArray[0]); i++) {
		if (expandCapBank3State(cbpArray[i])) {
		  stepCooldown = STEP_COOLDOWN;
		  bankState++;
		  set_bypass_expand(bankState);
		  SEGGER_RTT_printf(0, "\t(step_cap_up) Cap bank %d expanded. Bank state: %d\n", i, bankState);
		  return 1;
		}
	}
	return 0;
}

/**
 * @brief Decreases capacitance by smallest available step
 *
 * @retval 1 on success, 0 on failure
 */
uint8_t step_cap_down() {
  size_t i;
  int8_t ret_val;
  for (i = (sizeof(cbpArray) / sizeof(cbpArray[0])); i--> 0;) {
	  ret_val = contractCapBank3State(cbpArray[i]);
	  if (ret_val) {
      stepCooldown = STEP_COOLDOWN;
      bankState--;
      set_bypass_contract(bankState);
      SEGGER_RTT_printf(0, "\t(step_cap_down) Cap bank %d contracted. Bank state: %d\n", i, bankState);
      if (ret_val == 1){
    	  return 1; 	// Only return if bank was contracted from par to ser
      }
    }
  }
  return 0;
}

/**
 * @brief Resets all switches to initial state
 */
void reset_callback(void) {
  // Reset all cap banks to minimum capacitance
  for (size_t i = 0; i < sizeof(cbpArray)/sizeof(cbpArray[0]); i++) {
    initCapBank(cbpArray[i]);
    // Bypass all diodes
    set_bypass_expand(0);
    bankState = 0;
    stepCooldown = 0;
    SEGGER_RTT_printf(0, "(reset_callback) Cap bank %d reset\n", i);
  }
}

/**
 * @brief Connects all cap banks in parallel and bypasses output diodes for discharge
 */
void discharge_callback(void) {
  SEGGER_RTT_printf(0, "(discharge_callback) Discharging cap banks...\n");

  // Set all banks to parallel mode
  for(size_t i = sizeof(cbpArray)/sizeof(cbpArray[0]); i > 0; i--){
    setCapBankState(cbpArray[i - 1], CONNECTED_PAR);
    SEGGER_RTT_printf(0, "(discharge_callback) Cap bank %d set to parallel connected\n", i - 1);
  }

  // Bypass output diodes
  set_bypass_expand(0);
  SEGGER_RTT_printf(0, "(discharge_callback) Bypassing output diodes\n");
}

/**
 * @brief Enables SoC and sensors
 */
void enable_sss(void) {
  io_exp_port_0_set_bits(IO_EXP_PORT_0_SSS_MASK);
  SEGGER_RTT_printf(0, "(enable_sss) SSS enabled\n");
}

/**
 * @brief Disables SoC and sensors
 */
void disable_sss(void) {
  io_exp_port_0_clear_bits(IO_EXP_PORT_0_SSS_MASK);
  SEGGER_RTT_printf(0, "(disable_sss) SSS disabled\n");
}

volatile void (*g_enable_sss)(void) = enable_sss;

/**
 * @brief Dummy function to prevent unessesary I2C transmits
 */
void dummy_sss(void) {
  return;
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  SEGGER_RTT_Init();

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ADC1_Init();
  MX_LPTIM1_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */

  // Set all expander pins to output mode
  io_exp_init();

  __enable_irq();

	// Initially turn off SSS
	disable_sss();

	// Init all cap banks
	for(size_t i = 0; i < sizeof(cbpArray)/sizeof(cbpArray[0]); i++){
		initCapBank(cbpArray[i]);
		SEGGER_RTT_printf(0, "(main) Cap bank %d initialized\n", i + 1);
	}
	// bypass all diodes
	set_bypass_expand(0);

  __HAL_ADC_CLEAR_FLAG(&hadc1, ADC_FLAG_EOSMP);
  __HAL_ADC_ENABLE_IT(&hadc1, ADC_IT_EOSMP);

  HAL_ADC_Start_IT(&hadc1);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  //HAL_GPIO_TogglePin(GPIOA, B5_MODE_Pin);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV1;
  RCC_OscInitStruct.PLL.PLLN = 8;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.LowPowerAutoPowerOff = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.SamplingTimeCommon1 = ADC_SAMPLETIME_1CYCLE_5;
  hadc1.Init.SamplingTimeCommon2 = ADC_SAMPLETIME_1CYCLE_5;
  hadc1.Init.OversamplingMode = DISABLE;
  hadc1.Init.TriggerFrequencyMode = ADC_TRIGGER_FREQ_HIGH;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLINGTIME_COMMON_1;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x10B17DB5;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief LPTIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_LPTIM1_Init(void)
{

  /* USER CODE BEGIN LPTIM1_Init 0 */

  /* USER CODE END LPTIM1_Init 0 */

  /* USER CODE BEGIN LPTIM1_Init 1 */

  /* USER CODE END LPTIM1_Init 1 */
  hlptim1.Instance = LPTIM1;
  hlptim1.Init.Clock.Source = LPTIM_CLOCKSOURCE_APBCLOCK_LPOSC;
  hlptim1.Init.Clock.Prescaler = LPTIM_PRESCALER_DIV128;
  hlptim1.Init.Trigger.Source = LPTIM_TRIGSOURCE_SOFTWARE;
  hlptim1.Init.OutputPolarity = LPTIM_OUTPUTPOLARITY_HIGH;
  hlptim1.Init.UpdateMode = LPTIM_UPDATE_IMMEDIATE;
  hlptim1.Init.CounterSource = LPTIM_COUNTERSOURCE_INTERNAL;
  hlptim1.Init.Input1Source = LPTIM_INPUT1SOURCE_GPIO;
  hlptim1.Init.Input2Source = LPTIM_INPUT2SOURCE_GPIO;
  if (HAL_LPTIM_Init(&hlptim1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN LPTIM1_Init 2 */

  /* ARR=49999 to achieve 10 Hz update rate (rate = clock/div/(ARR+1)) */
  HAL_LPTIM_Counter_Start_IT(&hlptim1, 49999);

  /* USER CODE END LPTIM1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, B5_MODE_Pin|B4_EN_Pin|B4_MODE_Pin|B3_EN_Pin
                          |B3_MODE_Pin|B2_EN_Pin|B2_MODE_Pin|B1_EN_Pin
                          |B1_MODE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : CONTROL_Pin */
  GPIO_InitStruct.Pin = CONTROL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT; 	// GPIO_MODE_IT_RISING_FALLING
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(CONTROL_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : B5_MODE_Pin B4_EN_Pin B4_MODE_Pin B3_EN_Pin
                           B3_MODE_Pin B2_EN_Pin B2_MODE_Pin B1_EN_Pin
                           B1_MODE_Pin */
  GPIO_InitStruct.Pin = B5_MODE_Pin|B4_EN_Pin|B4_MODE_Pin|B3_EN_Pin
                          |B3_MODE_Pin|B2_EN_Pin|B2_MODE_Pin|B1_EN_Pin
                          |B1_MODE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : VHIGH_Pin */
  GPIO_InitStruct.Pin = VHIGH_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(VHIGH_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : VLOW_Pin */
  GPIO_InitStruct.Pin = VLOW_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(VLOW_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI4_15_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /*Configure I2C pins : I2C_SCL, I2C_SDA */
  GPIO_InitStruct.Pin = I2C_SCL_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(I2C_SCL_GPIO_Port, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = I2C_SDA_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(I2C_SDA_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

void HAL_LPTIM_AutoReloadMatchCallback(LPTIM_HandleTypeDef *hlptim)
{

  //HAL_GPIO_TogglePin(GPIOA, B5_MODE_Pin); 	% Test

#if USE_ADC == 1
  // Start ADC conversion
  HAL_ADC_Start_IT(&hadc1);
  return;
#else
  // Checks low voltage comparator. Low indicates voltage < 2.0V
  if (HAL_GPIO_ReadPin(VLOW_GPIO_Port, VLOW_Pin) == GPIO_PIN_RESET) {
    step_cap_down();
    return;
  }

  // Checks high voltage comparator. High indicates voltage > 3.4V
  if (HAL_GPIO_ReadPin(VHIGH_GPIO_Port, VHIGH_Pin) == GPIO_PIN_SET) {
    step_cap_up();
    return;
  }
#endif
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{
  if (!(hadc->Instance == ADC1)) {
    return;
  }

  //HAL_ADC_Stop_IT(&hadc1);

  uint16_t adc_val = 0;
  float voltage = 0;

  uint8_t board_num = 2;
  float adc_gain = 0;

  switch (board_num){
	  case 1:
		  adc_gain = 1.083;
		  break;
	  case 2:
		  adc_gain = 1.065; 	//	+0.1 offset
		  break;
	  case 3:
		  adc_gain = 1.045;
		  break;
  }

  adc_val = HAL_ADC_GetValue(&hadc1);
  voltage = (float)adc_val/4096.0 * 3.3 * 2.0 * adc_gain +0.1;	// 12-bit, (presumably) Vref = VDDA = 3.3V, 1:1 voltage divider * gain error comp

  if ((voltage > ADC_SSS_ON_THRESH) && (SSS_Active == 0)) {
    enable_sss();
    SSS_Active = 1;
    // Disable SSS to prevent unnecessary I2C transmits
    //g_enable_sss = dummy_sss;
  } else if ((voltage < ADC_SSS_OFF_THRESH) && (SSS_Active == 1)) {
	  if (SSS_Shutdown_Debounce >= 5){
		  disable_sss();
		  SSS_Active = 0;
		  SSS_Shutdown_Debounce = 0;
	  }
	  SSS_Shutdown_Debounce += 1;
  }

  if (stepCooldown) {
    stepCooldown--;
    SEGGER_RTT_printf(0, "ADC Voltage: %d. Cooling down.\n", (int)(voltage*1000.0));
    return;
  } else {
	  if (Drain_Stage) {
		  SEGGER_RTT_printf(0, "ADC Voltage: %d. Drain Stage active!\n", (int)(voltage*1000.0));
	  } else {
		  SEGGER_RTT_printf(0, "ADC Voltage: %d\n", (int)(voltage*1000.0));
	  }

	  // Only execute if drain stage is inactive
	  if (Drain_Stage == 0){
		  if (voltage > ADC_VHIGH_THRESH) {
			  step_cap_up();
		  } else if (voltage < ADC_VLOW_THRESH) {
			  step_cap_down();
		  }
	  }
  }

  if ((Drain_Stage == 0) && (HAL_GPIO_ReadPin (CONTROL_GPIO_Port, CONTROL_Pin))){
		SEGGER_RTT_printf(0, "Rising Edge!\n");
	    discharge_callback();
	    Drain_Stage = 1;
  } else if ((Drain_Stage == 1) && (HAL_GPIO_ReadPin (CONTROL_GPIO_Port, CONTROL_Pin)==0)){
		SEGGER_RTT_printf(0, "Falling Edge!\n");
		reset_callback();
		Drain_Stage = 0;
  }



  // Print out with RTT
  if (g_time_since_adc_print_ms >= ADC_PRINT_PERIOD_MS) {
    g_time_since_adc_print_ms = 0;
    //SEGGER_RTT_printf(0, "(HAL_ADC_ConvCpltCallback) Current voltage: \n\tADC: %d, Voltage: %.2f\n", adc_val, voltage);
  } else {
    g_time_since_adc_print_ms += 100; // Timer is 10Hz
  }
}

/*
void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
	if (__HAL_GPIO_EXTI_GET_RISING_IT(CONTROL_Pin)) {
		SEGGER_RTT_printf(0, "Rising Edge!\n");
	    //discharge_callback();
	    Drain_Stage = 1;
	}
	__HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin); // Clears The Interrupt Flag
}

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	if (__HAL_GPIO_EXTI_GET_FALLING_IT(CONTROL_Pin)) {
		SEGGER_RTT_printf(0, "Falling Edge!\n");
		//reset_callback();
		Drain_Stage = 0;
	}
	__HAL_GPIO_EXTI_CLEAR_IT(GPIO_Pin); // Clears The Interrupt Flag
}
*/

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
