/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines.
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
#include "stm32f4xx_it.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

extern uint8_t Tx1Data[4096], Tx2Data[4096], Tx3Data[4096], Tx4Data[4096], Tx6Data[4096];
extern uint8_t Tx1_Flag, Tx2_Flag, Tx3_Flag, Tx4_Flag, Tx6_Flag;
extern uint8_t Rx1_Flag, Rx2_Flag, Rx3_Flag, Rx4_Flag, Rx6_Flag;

extern uint8_t Tx_Flag[1];
extern uint8_t Rx_Flag[1];

#include "PORT_MACRO.h"
#include "Variables.h"

//#include "INIT.h"
//#include "SERIAL_PORT_V1.h"
//#include "Memory.h"
//#include "CRC_Code.h"
//#include "Com1_Filter.h"
//#include "Integer_2_ASCII.h"


/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */

/* USER CODE END TD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */




/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
extern TIM_HandleTypeDef htim3;
extern TIM_HandleTypeDef htim4;
extern UART_HandleTypeDef huart4;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart3;
extern UART_HandleTypeDef huart6;
/* USER CODE BEGIN EV */

/* USER CODE END EV */

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
  /* USER CODE BEGIN NonMaskableInt_IRQn 0 */

  /* USER CODE END NonMaskableInt_IRQn 0 */
  /* USER CODE BEGIN NonMaskableInt_IRQn 1 */
   while (1)
  {
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  /* USER CODE BEGIN HardFault_IRQn 0 */

  /* USER CODE END HardFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_HardFault_IRQn 0 */
    /* USER CODE END W1_HardFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  /* USER CODE BEGIN MemoryManagement_IRQn 0 */

  /* USER CODE END MemoryManagement_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */
    /* USER CODE END W1_MemoryManagement_IRQn 0 */
  }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  /* USER CODE BEGIN BusFault_IRQn 0 */

  /* USER CODE END BusFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_BusFault_IRQn 0 */
    /* USER CODE END W1_BusFault_IRQn 0 */
  }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  /* USER CODE BEGIN UsageFault_IRQn 0 */

  /* USER CODE END UsageFault_IRQn 0 */
  while (1)
  {
    /* USER CODE BEGIN W1_UsageFault_IRQn 0 */
    /* USER CODE END W1_UsageFault_IRQn 0 */
  }
}

/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
  /* USER CODE BEGIN SVCall_IRQn 0 */

  /* USER CODE END SVCall_IRQn 0 */
  /* USER CODE BEGIN SVCall_IRQn 1 */

  /* USER CODE END SVCall_IRQn 1 */
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{
  /* USER CODE BEGIN DebugMonitor_IRQn 0 */

  /* USER CODE END DebugMonitor_IRQn 0 */
  /* USER CODE BEGIN DebugMonitor_IRQn 1 */

  /* USER CODE END DebugMonitor_IRQn 1 */
}

/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
  /* USER CODE BEGIN PendSV_IRQn 0 */

  /* USER CODE END PendSV_IRQn 0 */
  /* USER CODE BEGIN PendSV_IRQn 1 */

  /* USER CODE END PendSV_IRQn 1 */
}

/**
  * @brief This function handles System tick timer.
  */
void SysTick_Handler(void)
{
  /* USER CODE BEGIN SysTick_IRQn 0 */

	 uint8_t i;

		++Reg_Systick;                                                  //   1 Cycle


		for(i=0; i <100; ++i)
		   {
			 if(TIMER[i] < 0xFFFFFFFF)
			  {
				++TIMER[i];
			  }


		   }


  /* USER CODE END SysTick_IRQn 0 */
  HAL_IncTick();
  /* USER CODE BEGIN SysTick_IRQn 1 */

  /* USER CODE END SysTick_IRQn 1 */
}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles RCC global interrupt.
  */
void RCC_IRQHandler(void)
{
  /* USER CODE BEGIN RCC_IRQn 0 */

  /* USER CODE END RCC_IRQn 0 */
  /* USER CODE BEGIN RCC_IRQn 1 */

  /* USER CODE END RCC_IRQn 1 */
}

/**
  * @brief This function handles TIM3 global interrupt.
  */
void TIM3_IRQHandler(void)
{
  /* USER CODE BEGIN TIM3_IRQn 0 */

  /* USER CODE END TIM3_IRQn 0 */
  HAL_TIM_IRQHandler(&htim3);
  /* USER CODE BEGIN TIM3_IRQn 1 */

  /* USER CODE END TIM3_IRQn 1 */
}

/**
  * @brief This function handles TIM4 global interrupt.
  */
void TIM4_IRQHandler(void)
{
  /* USER CODE BEGIN TIM4_IRQn 0 */

	++T4_Count;
	if(T4_Count>500)
	{
		//HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_12);
		T4_Count = 0;
	}

	if(Com1_Flag == 1)
		{
		  if(Com1_Timer<10)
		  {
			  Com1_Timer++;
		  }


		  else
		  {
			  Com1_Rcv_Counter=Com1_ByteCnt;
			  Com1_Trans=1;
			  Rx1_Flag=1;
		  }
		}

	if(Com2_Flag == 1)
		{
		  if(Com2_Timer<10)
		  {
			  Com2_Timer++;
		  }


		  else
		  {
			  Com2_Rcv_Counter=Com2_ByteCnt;
			  Com2_Trans=1;
			  Rx2_Flag=1;
		  }
		}

	if(Com3_Flag == 1)
		{
		  if(Com3_Timer<10)
		  {
			  Com3_Timer++;
		  }


		  else
		  {
			  Com3_Rcv_Counter=Com3_ByteCnt;
			  Com3_Trans=1;
			  Rx3_Flag=1;
		  }
		}

	if(Com4_Flag == 1)
		{
		  if(Com4_Timer<10)
		  {
			  Com4_Timer++;
		  }


		  else
		  {
			  Com4_Rcv_Counter=Com4_ByteCnt;
			  Com4_Trans=1;
			  Rx4_Flag=1;
		  }
		}



	if(Com6_Flag == 1)
		{
		   if(Com6_Timer<10)
		   {
			  Com6_Timer++;
		   }

			else
		   {
			  Com6_Rcv_Counter=Com6_ByteCnt;
			  Com6_Trans=1;
			  Rx6_Flag=1;

		   }
		}


  /* USER CODE END TIM4_IRQn 0 */
  HAL_TIM_IRQHandler(&htim4);
  /* USER CODE BEGIN TIM4_IRQn 1 */

  /* USER CODE END TIM4_IRQn 1 */
}

/**
  * @brief This function handles USART1 global interrupt.
  */
void USART1_IRQHandler(void)
{
  /* USER CODE BEGIN USART1_IRQn 0 */

	Com1_Timer=0;
    Com1_Flag=1;

    Com1_Buffer[Com1_ByteCnt] = USART1->DR;

    ++Com1_ByteCnt;

    if(Com1_ByteCnt > 1000)
      {
          	Com1_ByteCnt=1001;
            //Com1_Trans=1;
      }


  /* USER CODE END USART1_IRQn 0 */
  HAL_UART_IRQHandler(&huart1);
  /* USER CODE BEGIN USART1_IRQn 1 */

  /* USER CODE END USART1_IRQn 1 */
}

/**
  * @brief This function handles USART2 global interrupt.
  */
void USART2_IRQHandler(void)
{
  /* USER CODE BEGIN USART2_IRQn 0 */

	Com2_Timer=0;
	Com2_Flag=1;

	Com2_Buffer[Com2_ByteCnt] = USART2->DR;

    ++Com2_ByteCnt;

   if(Com2_ByteCnt > 1000)
      {
      	Com2_ByteCnt=1001;
        //Com2_Trans=1;
      }


  /* USER CODE END USART2_IRQn 0 */
  HAL_UART_IRQHandler(&huart2);
  /* USER CODE BEGIN USART2_IRQn 1 */

  /* USER CODE END USART2_IRQn 1 */
}

/**
  * @brief This function handles USART3 global interrupt.
  */
void USART3_IRQHandler(void)
{
  /* USER CODE BEGIN USART3_IRQn 0 */

	Com3_Timer=0;
	Com3_Flag=1;

	Com3_Buffer[Com3_ByteCnt] = USART3->DR;

    ++Com3_ByteCnt;

   if(Com3_ByteCnt > 1000)
      {
      	Com3_ByteCnt=1001;
        //Com6_Trans=1;
      }


  /* USER CODE END USART3_IRQn 0 */
  HAL_UART_IRQHandler(&huart3);
  /* USER CODE BEGIN USART3_IRQn 1 */

  /* USER CODE END USART3_IRQn 1 */
}

/**
  * @brief This function handles UART4 global interrupt.
  */
void UART4_IRQHandler(void)
{
  /* USER CODE BEGIN UART4_IRQn 0 */

	Com4_Timer=0;
	Com4_Flag=1;

	Com4_Buffer[Com4_ByteCnt] = UART4->DR;

    ++Com4_ByteCnt;

   if(Com4_ByteCnt > 1000)
      {
      	Com4_ByteCnt=1001;
        //Com6_Trans=1;
      }


  /* USER CODE END UART4_IRQn 0 */
  HAL_UART_IRQHandler(&huart4);
  /* USER CODE BEGIN UART4_IRQn 1 */

  /* USER CODE END UART4_IRQn 1 */
}

/**
  * @brief This function handles USART6 global interrupt.
  */
void USART6_IRQHandler(void)
{
  /* USER CODE BEGIN USART6_IRQn 0 */

	Com6_Timer=0;
	Com6_Flag=1;

	Com6_Buffer[Com6_ByteCnt] = USART6->DR;

    ++Com6_ByteCnt;

   if(Com6_ByteCnt > 1000)
      {
      	Com6_ByteCnt=1001;
        //Com6_Trans=1;
      }





  /* USER CODE END USART6_IRQn 0 */
  HAL_UART_IRQHandler(&huart6);
  /* USER CODE BEGIN USART6_IRQn 1 */

  /* USER CODE END USART6_IRQn 1 */
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
