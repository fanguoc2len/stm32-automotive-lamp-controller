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

#include"vehicle_status.h"
#include "can_signals.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
	LAMP_OFF = 0,
	LAMP_ON,
	LAMP_BLINK
} LampState_t;

typedef enum
{
    LAMP_LEFT = 0,
    LAMP_RIGHT,
    LAMP_COUNT
} LampIndex_t;

typedef struct
{
	LampState_t state;
	uint32_t state_last_tick;
	uint32_t blink_last_tick;
	uint32_t vehicle_status;
	uint8_t output_on;
} LampController_t;

typedef enum
{
    LAMP_COMMAND_OFF = 0,
    LAMP_COMMAND_LEFT,
    LAMP_COMMAND_RIGHT,
    LAMP_COMMAND_HAZARD
} LampCommand_t;

typedef struct{
	uint32_t input_status;
	LampCommand_t expected_command;
}LampCommandTestCase_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/*static LampState_t lamp_state = LAMP_OFF;
static uint32_t state_last_tick = 0U;
static uint32_t blink_last_tick = 0u;
static uint32_t vehicle_status = 0u;
*/
static LampCommand_t current_lamp_command = LAMP_COMMAND_OFF;
static CanVehicleData_t received_vehicle_data;
static uint32_t button_last_accepted_tick = 0U;
static uint32_t vehicle_status = 0U;
static uint8_t common_blink_phase = 0U;
static uint32_t common_blink_last_tick = 0U;
static const uint32_t button_debounce_period_ms = 0U;
static const uint32_t lamp_state_period_ms = 3000U;
static const uint32_t lamp_blink_period_ms = 500U;
static volatile uint8_t button_event_pending = 0U;
static uint32_t vehicle_message_last_tick = 0U;
static uint8_t vehicle_message_received = 0U;
static const uint32_t vehicle_message_timeout_ms = 100U;
static LampController_t lamps[LAMP_COUNT] =
{
	[LAMP_LEFT] =
	{
		.state = LAMP_OFF,
		.state_last_tick = 0U,
		.blink_last_tick = 0U,
		.output_on = 0U
},

	[LAMP_RIGHT] =
	{
		.state = LAMP_OFF,
		.state_last_tick = 0U,
		.blink_last_tick = 0U,
		.output_on = 0U
	}
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
/* USER CODE BEGIN PFP */
//static void Status_Set(uint32_t *status, uint32_t mask);
//static void Status_Clear(uint32_t *status, uint32_t mask);
//static uint8_t Status_IsSet(uint32_t status, uint32_t mask);
static void LampOutputs_Update(LampCommand_t command,
                               uint32_t now);
static LampCommand_t LampCommand_Get(uint32_t status);
static uint8_t LampLogic_RunSelfTest(void);
static uint8_t Time_IsElapsed(uint32_t now,uint32_t last_tick,uint32_t period);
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
  /* USER CODE BEGIN 2 */
  //lamp.state_last_tick = HAL_GetTick();
  //lamp.blink_last_tick = HAL_GetTick();

  static const uint8_t example_can_data[4] =
  {
      0xA0U, 0x0FU, 0x50U, 0x02U
  };

  if (CanSignals_DecodeVehicle(
          example_can_data,
          4U,
          &received_vehicle_data) != CAN_SIGNALS_OK)
  {
      Error_Handler();
  }

  button_last_accepted_tick = HAL_GetTick();

  for (uint32_t index = 0U;
	   index < (uint32_t)LAMP_COUNT;
	   index++)
  {
	  lamps[index].state_last_tick = HAL_GetTick();
	  lamps[index].blink_last_tick = HAL_GetTick();
  }

  vehicle_status = received_vehicle_data.vehicle_status;
  vehicle_message_last_tick = HAL_GetTick();
  vehicle_message_received = 1U;
  //vehicle_status |= STATUS_IGNITION_ON;
  //vehicle_status |= STATUS_LEFT_REQUEST;
  //vehicle_status &= ~STATUS_IGNITION_ON;
  //vehicle_status ^= STATUS_HAZARD_REQUEST;
  if(LampLogic_RunSelfTest() == 0U){
	  Error_Handler();
  }

  if (VehicleStatus_Set(&vehicle_status,
                        STATUS_IGNITION_ON) != VEHICLE_STATUS_OK)
  {
      Error_Handler();
  }

  if (VehicleStatus_Set(&vehicle_status,
                        STATUS_LEFT_REQUEST) != VEHICLE_STATUS_OK)
  {
      Error_Handler();
  }

  if (VehicleStatus_Clear(&vehicle_status,
                          STATUS_IGNITION_ON) != VEHICLE_STATUS_OK)
  {
      Error_Handler();
  }

  VehicleStatus_Set(&vehicle_status, STATUS_IGNITION_ON);
  VehicleStatus_Set(&vehicle_status, STATUS_LEFT_REQUEST);
  VehicleStatus_Clear(&vehicle_status, STATUS_IGNITION_ON);
  VehicleStatus_Set(&vehicle_status, STATUS_HAZARD_REQUEST);
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint32_t now = HAL_GetTick();

    current_lamp_command = LampCommand_Get(vehicle_status);
    LampOutputs_Update(current_lamp_command, now);
    if (button_event_pending != 0U)
    {
    	button_event_pending = 0u;

    	if (Time_IsElapsed(now,button_last_accepted_tick,button_debounce_period_ms) != 0U){

    	button_last_accepted_tick = now;
    	if (VehicleStatus_Toggle(&vehicle_status,STATUS_LEFT_REQUEST) != VEHICLE_STATUS_OK)
    	{
    		Error_Handler();
    	}
      }
    	current_lamp_command = LampCommand_Get(vehicle_status);
    }


    if ((vehicle_message_received == 0U) ||
           (Time_IsElapsed(now,
                           vehicle_message_last_tick,
                           vehicle_message_timeout_ms) != 0U))
       {
           vehicle_status = 0U;
       }

    //if ((vehicle_status & STATUS_LEFT_REQUEST) != 0U){

    //}

    if (VehicleStatus_IsSet(lamps[LAMP_LEFT].vehicle_status, STATUS_LEFT_REQUEST) != 0U)
    {
        /* Yêu cầu xi-nhan trái đang bật */
    }

    //if((uint32_t)(now - lamps[LAMP_LEFT].state_last_tick) >= 3000U){
    /*if(Time_IsElapsed(now,lamps[LAMP_LEFT].blink_last_tick,lamp_state_period_ms) != 0U){
    	lamps[LAMP_LEFT].state_last_tick = now;

    	switch (lamps[LAMP_LEFT].state){
    	case LAMP_OFF:
    		lamps[LAMP_LEFT].state = LAMP_ON;
    		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    		break;

    	case LAMP_ON:
    		lamps[LAMP_LEFT].state = LAMP_BLINK;
    		lamps[LAMP_LEFT].blink_last_tick = now;
    	    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    	    break;

    	case LAMP_BLINK:
    		lamps[LAMP_LEFT].state = LAMP_OFF;
    	    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
    	    break;
    		}
    }


    if (lamps[LAMP_LEFT].state == LAMP_BLINK){
    	if ((uint32_t)(now - lamps[LAMP_LEFT].blink_last_tick) >= 500U){
    		lamps[LAMP_LEFT].blink_last_tick = now;
    		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);
    	}
    }
  } */

  HAL_GPIO_WritePin(
      GPIOA,
      GPIO_PIN_5,
      (lamps[LAMP_LEFT].output_on != 0U)
          ? GPIO_PIN_SET
          : GPIO_PIN_RESET);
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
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
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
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
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);

  /*Configure GPIO pin : PA5 */
  GPIO_InitStruct.Pin = GPIO_PIN_5;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
static uint8_t Time_IsElapsed(uint32_t now, uint32_t last_tick, uint32_t period)
{
	if ((uint32_t)(now-last_tick) >= period){
		return 1U;
	}

	return 0U;
}

static LampCommand_t LampCommand_Get(uint32_t status)
{
    uint8_t ignition;
    uint8_t left_request;
    uint8_t right_request;
    uint8_t hazard_request;

    ignition = VehicleStatus_IsSet(status, STATUS_IGNITION_ON);
    left_request = VehicleStatus_IsSet(status, STATUS_LEFT_REQUEST);
    right_request = VehicleStatus_IsSet(status, STATUS_RIGHT_REQUEST);
    hazard_request = VehicleStatus_IsSet(status, STATUS_HAZARD_REQUEST);

    if ((hazard_request != 0U) ||
        ((left_request != 0U) && (right_request != 0U)))
    {
        return LAMP_COMMAND_HAZARD;
    }

    if (ignition == 0U)
    {
        return LAMP_COMMAND_OFF;
    }

    if (left_request != 0U)
    {
        return LAMP_COMMAND_LEFT;
    }

    if (right_request != 0U)
    {
        return LAMP_COMMAND_RIGHT;
    }

    return LAMP_COMMAND_OFF;
}

static void LampOutputs_Update(LampCommand_t command,
                               uint32_t now)
{
    lamps[LAMP_LEFT].output_on = 0U;
    lamps[LAMP_RIGHT].output_on = 0U;

    if (command == LAMP_COMMAND_OFF)
    {
        common_blink_phase = 0U;
        common_blink_last_tick = now;
        return;
    }

    if (Time_IsElapsed(now,
                       common_blink_last_tick,
                       lamp_blink_period_ms) != 0U)
    {
        common_blink_last_tick = now;
        common_blink_phase ^= 1U;
    }

    switch (command)
    {
    case LAMP_COMMAND_LEFT:
        lamps[LAMP_LEFT].output_on = common_blink_phase;
        break;

    case LAMP_COMMAND_RIGHT:
        lamps[LAMP_RIGHT].output_on = common_blink_phase;
        break;

    case LAMP_COMMAND_HAZARD:
        lamps[LAMP_LEFT].output_on = common_blink_phase;
        lamps[LAMP_RIGHT].output_on = common_blink_phase;
        break;

    case LAMP_COMMAND_OFF:
    default:
        break;
    }
}

static uint8_t LampLogic_RunSelfTest(void)
{
    static const LampCommandTestCase_t test_cases[] =
    {
        {
            0U,
            LAMP_COMMAND_OFF
        },
        {
            STATUS_IGNITION_ON,
            LAMP_COMMAND_OFF
        },
        {
            STATUS_IGNITION_ON | STATUS_LEFT_REQUEST,
            LAMP_COMMAND_LEFT
        },
        {
            STATUS_IGNITION_ON | STATUS_RIGHT_REQUEST,
            LAMP_COMMAND_RIGHT
        },
        {
            STATUS_HAZARD_REQUEST,
            LAMP_COMMAND_HAZARD
        },
        {
            STATUS_IGNITION_ON |
            STATUS_LEFT_REQUEST |
            STATUS_HAZARD_REQUEST,
            LAMP_COMMAND_HAZARD
        },
        {
            STATUS_LEFT_REQUEST | STATUS_RIGHT_REQUEST,
            LAMP_COMMAND_HAZARD
        }
    };

    uint32_t test_count =
        (uint32_t)(sizeof(test_cases) / sizeof(test_cases[0]));

    for (uint32_t index = 0U; index < test_count; index++)
    {
        LampCommand_t actual_command;

        actual_command =
            LampCommand_Get(test_cases[index].input_status);

        if (actual_command != test_cases[index].expected_command)
        {
            return 0U;
        }
    }

    return 1U;
}
/*static void Status_Set(uint32_t *status, uint32_t mask){
	*status |= mask;
}

static void Status_Clear(uint32_t *status, uint32_t mask){
	*status &= ~mask;
}

static uint8_t Status_IsSet(uint32_t status, uint32_t mask)
{
    if ((status & mask) != 0U)
    {
        return 1U;
    }

    return 0U;
}

void HAL_GPIO_EXIT_Callback(uint16_t GPIO_PIN)
{
	if (GPIO_PIN == GPIO_PIN_0)
	{
		button_event_pending = 1U;
	}
}
*/
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void){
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
