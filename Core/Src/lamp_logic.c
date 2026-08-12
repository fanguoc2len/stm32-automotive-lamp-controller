#include "lamp_logic.h"

#include "app_config.h"
#include "vehicle_status.h"

#include <stddef.h>

LampCommand_t LampLogic_GetCommand(uint32_t vehicle_status)
{
    uint8_t ignition;
    uint8_t left_request;
    uint8_t right_request;
    uint8_t hazard_request;

    ignition = VehicleStatus_IsSet(vehicle_status, STATUS_IGNITION_ON);
    left_request = VehicleStatus_IsSet(vehicle_status, STATUS_LEFT_REQUEST);
    right_request = VehicleStatus_IsSet(vehicle_status, STATUS_RIGHT_REQUEST);
    hazard_request = VehicleStatus_IsSet(
        vehicle_status,
        STATUS_HAZARD_REQUEST);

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

void LampController_Init(LampController_t *controller, uint32_t now)
{
    if (controller != NULL)
    {
        controller->command = LAMP_COMMAND_OFF;
        controller->phase_last_tick = now;
        controller->phase_on = 0U;
    }
}

void LampController_Update(
    LampController_t *controller,
    uint32_t vehicle_status,
    uint8_t message_is_fresh,
    uint32_t now,
    LampOutputs_t *outputs)
{
    LampCommand_t next_command;

    if ((controller == NULL) || (outputs == NULL))
    {
        return;
    }

    outputs->left_on = 0U;
    outputs->right_on = 0U;

    next_command = (message_is_fresh != 0U)
        ? LampLogic_GetCommand(vehicle_status)
        : LAMP_COMMAND_OFF;

    if (next_command == LAMP_COMMAND_OFF)
    {
        controller->command = LAMP_COMMAND_OFF;
        controller->phase_on = 0U;
        controller->phase_last_tick = now;
        return;
    }

    if (controller->command == LAMP_COMMAND_OFF)
    {
        /* Turn on immediately for deterministic request response. */
        controller->phase_on = 1U;
        controller->phase_last_tick = now;
    }
    else
    {
        uint32_t elapsed = (uint32_t)(now - controller->phase_last_tick);
        uint32_t elapsed_periods =
            elapsed / APP_LAMP_BLINK_HALF_PERIOD_MS;

        if (elapsed_periods != 0U)
        {
            controller->phase_last_tick +=
                elapsed_periods * APP_LAMP_BLINK_HALF_PERIOD_MS;

            if ((elapsed_periods & 1U) != 0U)
            {
                controller->phase_on ^= 1U;
            }
        }
    }

    controller->command = next_command;

    switch (next_command)
    {
    case LAMP_COMMAND_LEFT:
        outputs->left_on = controller->phase_on;
        break;

    case LAMP_COMMAND_RIGHT:
        outputs->right_on = controller->phase_on;
        break;

    case LAMP_COMMAND_HAZARD:
        outputs->left_on = controller->phase_on;
        outputs->right_on = controller->phase_on;
        break;

    case LAMP_COMMAND_OFF:
    default:
        break;
    }
}
