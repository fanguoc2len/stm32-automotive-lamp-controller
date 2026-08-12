/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Automotive lamp controller application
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

#include "main.h"

/* USER CODE BEGIN Includes */
#include "app_config.h"
#include "can_rx_queue.h"
#include "can_signals.h"
#include "lamp_logic.h"
#include "vehicle_monitor.h"
/* USER CODE END Includes */

CAN_HandleTypeDef hcan;

/* USER CODE BEGIN PV */
static CanRxQueue_t can_rx_queue;
static VehicleMonitor_t vehicle_monitor;
static LampController_t lamp_controller;
static LampOutputs_t lamp_outputs;
static CanVehicleData_t received_vehicle_data;
static volatile uint32_t can_hal_error_status = HAL_CAN_ERROR_NONE;
static uint32_t can_decode_error_count = 0U;
static volatile uint32_t system_fault_status = 0U;
/* USER CODE END PV */

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN_Init(void);

/* USER CODE BEGIN PFP */
static void CAN_StartReception(void);
static void CAN_ProcessReceivedFrames(uint32_t now);
static void LampOutputs_WriteHardware(const LampOutputs_t *outputs);
static void Diagnostics_Update(uint32_t now);
/* USER CODE END PFP */

int main(void)
{
  uint32_t now;

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_CAN_Init();

  /* USER CODE BEGIN 2 */
  now = HAL_GetTick();
  CanRxQueue_Init(&can_rx_queue);
  VehicleMonitor_Init(&vehicle_monitor);
  LampController_Init(&lamp_controller, now);
  lamp_outputs.left_on = 0U;
  lamp_outputs.right_on = 0U;
  LampOutputs_WriteHardware(&lamp_outputs);
  CAN_StartReception();
  /* USER CODE END 2 */

  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint32_t safe_status;
    uint8_t message_is_fresh;

    now = HAL_GetTick();
    CAN_ProcessReceivedFrames(now);

    message_is_fresh = VehicleMonitor_IsFresh(&vehicle_monitor, now);
    safe_status = VehicleMonitor_GetSafeStatus(&vehicle_monitor, now);

    LampController_Update(
        &lamp_controller,
        safe_status,
        message_is_fresh,
        now,
        &lamp_outputs);

    LampOutputs_WriteHardware(&lamp_outputs);
    Diagnostics_Update(now);
  }
  /* USER CODE END WHILE */
}

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK |
                               RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_CAN_Init(void)
{
  hcan.Instance = CAN1;
  hcan.Init.Prescaler = 1U;
  hcan.Init.Mode = CAN_MODE_NORMAL;
  hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_13TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = ENABLE;
  hcan.Init.AutoWakeUp = DISABLE;
  hcan.Init.AutoRetransmission = ENABLE;
  hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.TransmitFifoPriority = DISABLE;

  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
}

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  __HAL_RCC_GPIOA_CLK_ENABLE();

  HAL_GPIO_WritePin(
      LAMP_LEFT_GPIO_Port,
      LAMP_LEFT_Pin | LAMP_RIGHT_Pin,
      GPIO_PIN_RESET);

  GPIO_InitStruct.Pin = LAMP_LEFT_Pin | LAMP_RIGHT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

/* USER CODE BEGIN 4 */
static void CAN_StartReception(void)
{
    CAN_FilterTypeDef filter = {0};

    filter.FilterBank = 0U;
    filter.FilterMode = CAN_FILTERMODE_IDMASK;
    filter.FilterScale = CAN_FILTERSCALE_32BIT;
    filter.FilterIdHigh = (uint32_t)(APP_VEHICLE_STATUS_CAN_ID << 5U);
    filter.FilterIdLow = 0U;
    filter.FilterMaskIdHigh = (uint32_t)(0x7FFU << 5U);
    /* Also require a standard data frame: IDE=0 and RTR=0. */
    filter.FilterMaskIdLow = 0x0006U;
    filter.FilterFIFOAssignment = CAN_RX_FIFO0;
    filter.FilterActivation = ENABLE;
    filter.SlaveStartFilterBank = 14U;

    if (HAL_CAN_ConfigFilter(&hcan, &filter) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_CAN_Start(&hcan) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_CAN_ActivateNotification(
            &hcan,
            CAN_IT_RX_FIFO0_MSG_PENDING |
            CAN_IT_RX_FIFO0_OVERRUN |
            CAN_IT_BUSOFF |
            CAN_IT_ERROR) != HAL_OK)
    {
        Error_Handler();
    }
}

static void CAN_ProcessReceivedFrames(uint32_t now)
{
    CanFrame_t frame;
    uint8_t frames_processed = 0U;

    while ((frames_processed < APP_CAN_RX_MAX_PER_CYCLE) &&
           (CanRxQueue_Pop(&can_rx_queue, &frame) == true))
    {
        if ((frame.id == APP_VEHICLE_STATUS_CAN_ID) &&
            (CanSignals_DecodeVehicle(
                 frame.data,
                 frame.dlc,
                 &received_vehicle_data) == CAN_SIGNALS_OK))
        {
            VehicleMonitor_Accept(
                &vehicle_monitor,
                received_vehicle_data.vehicle_status,
                now);
        }
        else
        {
            can_decode_error_count++;
        }

        frames_processed++;
    }
}

static void LampOutputs_WriteHardware(const LampOutputs_t *outputs)
{
    if (outputs == NULL)
    {
        HAL_GPIO_WritePin(
            LAMP_LEFT_GPIO_Port,
            LAMP_LEFT_Pin | LAMP_RIGHT_Pin,
            GPIO_PIN_RESET);
        return;
    }

    HAL_GPIO_WritePin(
        LAMP_LEFT_GPIO_Port,
        LAMP_LEFT_Pin,
        (outputs->left_on != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    HAL_GPIO_WritePin(
        LAMP_RIGHT_GPIO_Port,
        LAMP_RIGHT_Pin,
        (outputs->right_on != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

static void Diagnostics_Update(uint32_t now)
{
    uint32_t faults = 0U;

    if (can_rx_queue.overflow_count != 0U)
    {
        faults |= APP_FAULT_CAN_QUEUE_OVERFLOW;
    }

    if (can_decode_error_count != 0U)
    {
        faults |= APP_FAULT_CAN_DECODE;
    }

    if (VehicleMonitor_IsFresh(&vehicle_monitor, now) == 0U)
    {
        faults |= APP_FAULT_COMM_TIMEOUT;
    }

    if ((can_hal_error_status & HAL_CAN_ERROR_BOF) != 0U)
    {
        faults |= APP_FAULT_CAN_BUS_OFF;
    }

    system_fault_status = faults;
}

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *can_handle)
{
    CAN_RxHeaderTypeDef header;
    CanFrame_t frame = {0};

    if ((can_handle == NULL) || (can_handle->Instance != CAN1))
    {
        return;
    }

    if (HAL_CAN_GetRxMessage(
            can_handle,
            CAN_RX_FIFO0,
            &header,
            frame.data) != HAL_OK)
    {
        can_hal_error_status |= HAL_CAN_GetError(can_handle);
        return;
    }

    if ((header.IDE == CAN_ID_STD) &&
        (header.RTR == CAN_RTR_DATA) &&
        (header.DLC <= CAN_FRAME_DATA_SIZE))
    {
        frame.id = header.StdId;
        frame.dlc = (uint8_t)header.DLC;
        (void)CanRxQueue_PushFromISR(&can_rx_queue, &frame);
    }
}

void HAL_CAN_ErrorCallback(CAN_HandleTypeDef *can_handle)
{
    if ((can_handle != NULL) && (can_handle->Instance == CAN1))
    {
        can_hal_error_status |= HAL_CAN_GetError(can_handle);
    }
}
/* USER CODE END 4 */

void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  HAL_GPIO_WritePin(
      LAMP_LEFT_GPIO_Port,
      LAMP_LEFT_Pin | LAMP_RIGHT_Pin,
      GPIO_PIN_RESET);
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
  (void)file;
  (void)line;
}
#endif /* USE_FULL_ASSERT */
