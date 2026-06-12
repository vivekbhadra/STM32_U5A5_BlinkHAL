/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
  
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h> /* For printf */
/* USER CODE END Includes */
  
/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
  
/* USER CODE END PTD */
  
/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
  
/* USER CODE END PD */
  
/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
  
/* USER CODE END PM */
  
/* Private variables ---------------------------------------------------------*/
  
COM_InitTypeDef BspCOMInit;
  
PCD_HandleTypeDef hpcd_USB_OTG_HS;
  
/* USER CODE BEGIN PV */
extern UART_HandleTypeDef hcom_uart[]; /* Handle from STM32 BSP */
/* USER CODE END PV */
  
/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void SystemPower_Config(void);
static void MX_GPIO_Init(void);
static void MX_ICACHE_Init(void);
__attribute__((unused)) static void MX_USB_OTG_HS_PCD_Init(void);
/* USER CODE BEGIN PFP */
static void MX_TIM4_Init_Custom(void);
static void Print_Timer_Diagnostics(uint32_t iteration);
/* USER CODE END PFP */
  
/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
  
/* USER CODE END 0 */
  
/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  
  /* USER CODE BEGIN 1 */
  /* 1. Force the Vector Table to point to your application offset */
  SCB->VTOR = 0x08040000UL;
  
  /* 2. Re-enable global interrupts (disabled by the bootloader) */
  __enable_irq();
  /* USER CODE END 1 */
  
  /* MCU Configuration--------------------------------------------------------*/
  
  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();
  
  /* USER CODE BEGIN Init */
  
  /* USER CODE END Init */
  
  /* Configure the System Power */
  SystemPower_Config();
  
  /* Configure the system clock */
  SystemClock_Config();
  
  /* USER CODE BEGIN SysInit */
  
  /* USER CODE END SysInit */
  
  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ICACHE_Init();
  //MX_USB_OTG_HS_PCD_Init();
  /* USER CODE BEGIN 2 */
  MX_TIM4_Init_Custom(); /* Initialize our 500ms test timer */
  /* USER CODE END 2 */
  
  /* Initialize leds */
  BSP_LED_Init(LED_GREEN);
  BSP_LED_Init(LED_BLUE);
  BSP_LED_Init(LED_RED);
  
  /* Initialize USER push-button, will be used to trigger an interrupt each time it's pressed.*/
  BSP_PB_Init(BUTTON_USER, BUTTON_MODE_EXTI);
  
  /* Initialize COM1 port (115200, 8 bits (7-bit data + 1 stop bit), no parity */
  BspCOMInit.BaudRate   = 115200;
  BspCOMInit.WordLength = COM_WORDLENGTH_8B;
  BspCOMInit.StopBits   = COM_STOPBITS_1;
  BspCOMInit.Parity     = COM_PARITY_NONE;
  BspCOMInit.HwFlowCtl  = COM_HWCONTROL_NONE;
  if (BSP_COM_Init(COM1, &BspCOMInit) != BSP_ERROR_NONE)
  {
    Error_Handler();
  }
  
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  uint32_t iteration = 0;

  /* Output real-time core registers and TIM4 status to console */
  HAL_Delay(3000); /* Wait 3 seconds for serial terminal to connect */
  Print_Timer_Diagnostics(iteration++);
  while (1)
  {
    /* Output real-time core registers and TIM4 status to console */
    // Print_Timer_Diagnostics(iteration++);

    /* Drive PC7 High (1) -> Turn Green LED ON */
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, 1);
    HAL_Delay(1000);
    /* Drive PC7 Low (0) -> Turn Green LED OFF */
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, 0);
    HAL_Delay(1000);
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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE4) != HAL_OK)
  {
    Error_Handler();
  }
  
  /** Initializes the CPU, AHB and APB buses clocks to run on internal HSI (16 MHz)
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;
  
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}
  
/**
  * @brief Power Configuration
  * @retval None
  */
static void SystemPower_Config(void)
{
  
  /*
   * Disable the internal Pull-Up in Dead Battery pins of UCPD peripheral
   */
  HAL_PWREx_DisableUCPDDeadBattery();
  
  /*
   * Switch to SMPS regulator instead of LDO
   */
  if (HAL_PWREx_ConfigSupply(PWR_SMPS_SUPPLY) != HAL_OK)
  {
    Error_Handler();
  }
/* USER CODE BEGIN PWR */
/* USER CODE END PWR */
}
  
/**
  * @brief ICACHE Initialization Function
  * @param None
  * @retval None
  */
static void MX_ICACHE_Init(void)
{
  
  /* USER CODE BEGIN ICACHE_Init 0 */
  
  /* USER CODE BEGIN ICACHE_Init 0 */
  
  /* USER CODE BEGIN ICACHE_Init 1 */
  
  /* USER CODE END ICACHE_Init 1 */
  
  /** Enable instruction cache in 1-way (direct mapped cache)
  */
  if (HAL_ICACHE_ConfigAssociativityMode(ICACHE_1WAY) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_ICACHE_Enable() != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ICACHE_Init 2 */
  
  /* USER CODE END ICACHE_Init 2 */
  
}
  
/**
  * @brief USB_OTG_HS Initialization Function
  * @param None
  * @retval None
  */
__attribute__((unused)) static void MX_USB_OTG_HS_PCD_Init(void)
{
  
  /* USER CODE BEGIN USB_OTG_HS_Init 0 */
  
  /* USER CODE BEGIN USB_OTG_HS_Init 0 */
  
  /* USER CODE BEGIN USB_OTG_HS_Init 1 */
  
  /* USER CODE END USB_OTG_HS_Init 1 */
  hpcd_USB_OTG_HS.Instance = USB_OTG_HS;
  hpcd_USB_OTG_HS.Init.dev_endpoints = 9;
  hpcd_USB_OTG_HS.Init.speed = PCD_SPEED_HIGH;
  hpcd_USB_OTG_HS.Init.phy_itface = USB_OTG_HS_EMBEDDED_PHY;
  hpcd_USB_OTG_HS.Init.Sof_enable = DISABLE;
  hpcd_USB_OTG_HS.Init.low_power_enable = DISABLE;
  hpcd_USB_OTG_HS.Init.lpm_enable = DISABLE;
  hpcd_USB_OTG_HS.Init.use_dedicated_ep1 = DISABLE;
  hpcd_USB_OTG_HS.Init.vbus_sensing_enable = DISABLE;
  hpcd_USB_OTG_HS.Init.dma_enable = DISABLE;
  if (HAL_PCD_Init(&hpcd_USB_OTG_HS) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USB_OTG_HS_Init 2 */
  
  /* USER CODE END USB_OTG_HS_Init 2 */
  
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
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(UCPD_DBn_GPIO_Port, UCPD_DBn_Pin, GPIO_PIN_RESET);
  
  /*Configure GPIO pin : VBUS_SENSE_Pin */
  GPIO_InitStruct.Pin = VBUS_SENSE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(VBUS_SENSE_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pin : UCPD_FLT_Pin */
  GPIO_InitStruct.Pin = UCPD_FLT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(UCPD_FLT_GPIO_Port, &GPIO_InitStruct);
  
  /*Configure GPIO pin : PB15 */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
  
  /*Configure GPIO pin : PA15 */
  GPIO_InitStruct.Pin = GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
  
  /*Configure GPIO pin : UCPD_DBn_Pin */
  GPIO_InitStruct.Pin = UCPD_DBn_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(UCPD_DBn_GPIO_Port, &GPIO_InitStruct);
  
  /* USER CODE BEGIN MX_GPIO_Init_2 */
  
  /* USER CODE END MX_GPIO_Init_2 */
}
  
/* USER CODE BEGIN 4 */
/**
  * @brief Custom configuration for TIM4 to test non-secure interrupts
  * @retval None
  */
static void MX_TIM4_Init_Custom(void)
{
  /* 1. Enable TIM4 peripheral clock */
  __HAL_RCC_TIM4_CLK_ENABLE();
  
  /* 2. Configure TIM4 prescaler and reload values */
  TIM4->PSC = 16000 - 1;   /* 16 MHz / 16000 = 1000 Hz (1 ms resolution) */
  TIM4->ARR = 500 - 1;     /* 500 ms delay reload value */
  
  /* 3. Force update event to load shadow registers immediately */
  TIM4->EGR = TIM_EGR_UG;
  
  /* 4. Clear update interrupt flag */
  TIM4->SR = ~TIM_SR_UIF;
  
  /* 5. Enable update interrupt */
  TIM4->DIER |= TIM_DIER_UIE;
  
  /* 6. Configure priority and enable TIM4 Interrupt in NVIC */
  HAL_NVIC_SetPriority(TIM4_IRQn, 3, 0);
  HAL_NVIC_EnableIRQ(TIM4_IRQn);
  
  /* 7. Enable Timer counter */
  TIM4->CR1 |= TIM_CR1_CEN;
}

/**
  * @brief  Prints raw processor, NVIC, and TIM4 register states to serial console
  */
static void Print_Timer_Diagnostics(uint32_t iteration)
{
  /* Read standard Core Register Exceptions */
  uint32_t primask   = __get_PRIMASK();
  uint32_t faultmask = __get_FAULTMASK();
  uint32_t basepri   = __get_BASEPRI();
  uint32_t control   = __get_CONTROL();
  uint32_t ipsr      = __get_IPSR();

  /* Read Core System Control block metrics */
  uint32_t vtor = SCB->VTOR;
  uint32_t scr  = SCB->SCR;
  uint32_t aircr = SCB->AIRCR;

  /* Read NVIC status arrays relative to TIM4 (IRQ 30) using safe standard CMSIS helpers */
  uint32_t is_enabled = NVIC_GetEnableIRQ(TIM4_IRQn);
  uint32_t is_pending = NVIC_GetPendingIRQ(TIM4_IRQn);
  uint32_t is_active  = NVIC_GetActive(TIM4_IRQn);
  uint32_t priority   = NVIC_GetPriority(TIM4_IRQn);

  /* Read NVIC target domain security routing array safely (ITNS0 maps to 0xE000E380) 
     We scale the address offset by dividing the IRQ vector by 32 */
  uint32_t itns_val = *(volatile uint32_t *)(0xE000E380 + ((TIM4_IRQn >> 5) * 4));
  uint32_t is_tim4_nonsecure = (itns_val & (1UL << (TIM4_IRQn & 0x1F))) != 0;

  printf("\r\n=================== C DIAGNOSTIC REPORT (Iter: %lu) ===================\r\n", iteration);
  printf("Active VTOR register (SCB->VTOR): 0x%08lX\r\n", vtor);
  printf("System Control Register (SCB->SCR): 0x%08lX\r\n", scr);
  printf("AIRCR register (SCB->AIRCR): 0x%08lX\r\n", aircr);
  
  printf("Exception Status:\r\n");
  printf("  PRIMASK (Global Mask) : %s\r\n", primask ? "ACTIVE (Interrupts Masked)" : "CLEARED (Interrupts Active)");
  printf("  FAULTMASK (Fault Mask): %s\r\n", faultmask ? "ACTIVE (All exceptions masked)" : "CLEARED");
  printf("  BASEPRI (Base Priority): %lu\r\n", basepri);
  printf("  CONTROL Register       : nPRIV=%s, SPSEL=%s\r\n", 
         (control & 1) ? "Unprivileged (User)" : "Privileged (Priv)", 
         (control & 2) ? "PSP (Process Stack)" : "MSP (Main Stack)");
  printf("  Active Exception (IPSR): %lu (0 = Thread mode, >0 = Handler mode)\r\n", ipsr);

  printf("NVIC Interrupt Status (IRQ %d - TIM4):\r\n", TIM4_IRQn);
  printf("  Enabled (ISER)        : %s\r\n", is_enabled ? "YES" : "NO");
  printf("  Pending (ISPR)        : %s\r\n", is_pending ? "YES" : "NO");
  printf("  Active  (IABR)        : %s\r\n", is_active ? "YES" : "NO");
  printf("  Priority level        : %lu\r\n", priority);
  printf("  Interrupt Target      : %s\r\n", is_tim4_nonsecure ? "NON-SECURE" : "SECURE (Targeting Bootloader vectors)");

  printf("TIM4 Register Status:\r\n");
  printf("  CR1  (Control 1)      : 0x%04lX (CEN: %s)\r\n", TIM4->CR1, (TIM4->CR1 & TIM_CR1_CEN) ? "Enabled" : "Disabled");
  printf("  DIER (Interrupt En)   : 0x%04lX (UIE: %s)\r\n", TIM4->DIER, (TIM4->DIER & TIM_DIER_UIE) ? "Active" : "Inactive");
  printf("  SR   (Status Reg)     : 0x%04lX (UIF: %s)\r\n", TIM4->SR, (TIM4->SR & TIM_SR_UIF) ? "Pending (Ticked)" : "None");
  printf("  CNT  (Counter Reg)    : %lu\r\n", TIM4->CNT);
  printf("  PSC  (Prescaler)      : %lu\r\n", TIM4->PSC);
  printf("  ARR  (Auto-Reload)    : %lu\r\n", TIM4->ARR);
  printf("=======================================================================\r\n");
}

/**
  * @brief TIM4 Global Interrupt Service Routine
  * @retval None
  */
void TIM4_IRQHandler(void)
{
  if (TIM4->SR & TIM_SR_UIF)
  {
    TIM4->SR = ~TIM_SR_UIF;    /* Clear interrupt flag */
    BSP_LED_Toggle(LED_BLUE);  /* Toggle Blue LED on each timer fire */
  }
}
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
#ifdef USE_FULL_ASSERT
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