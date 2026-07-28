#include "lamp_logic.h"
#include "vehicle_status.h"

typedef struct
{
    uint32_t input_status;
    LampCommand_t expected_command;
} LampCommandTestCase_t;

LampCommand_t LampLogic_GetCommand(uint32_t vehicle_status)
{
    uint8_t ignition;
    uint8_t left_request;
    uint8_t right_request;
    uint8_t hazard_request;

    ignition = VehicleStatus_IsSet(vehicle_status, STATUS_IGNITION_ON);
    left_request = VehicleStatus_IsSet(vehicle_status, STATUS_LEFT_REQUEST);
    right_request = VehicleStatus_IsSet(vehicle_status, STATUS_RIGHT_REQUEST);
    hazard_request = VehicleStatus_IsSet(vehicle_status,
                                          STATUS_HAZARD_REQUEST);

    if ((hazard_request != 0U)
        || ((left_request != 0U) && (right_request != 0U)))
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

uint8_t LampLogic_RunSelfTest(void)
{
    static const LampCommandTestCase_t test_cases[] =
    {
        { 0U, LAMP_COMMAND_OFF },
        { STATUS_IGNITION_ON, LAMP_COMMAND_OFF },
        {
            STATUS_IGNITION_ON | STATUS_LEFT_REQUEST,
            LAMP_COMMAND_LEFT
        },
        {
            STATUS_IGNITION_ON | STATUS_RIGHT_REQUEST,
            LAMP_COMMAND_RIGHT
        },
        { STATUS_HAZARD_REQUEST, LAMP_COMMAND_HAZARD },
        {
            STATUS_IGNITION_ON
                | STATUS_LEFT_REQUEST
                | STATUS_HAZARD_REQUEST,
            LAMP_COMMAND_HAZARD
        },
        {
            STATUS_LEFT_REQUEST | STATUS_RIGHT_REQUEST,
            LAMP_COMMAND_HAZARD
        }
    };
    const uint32_t test_count =
        (uint32_t)(sizeof(test_cases) / sizeof(test_cases[0]));
    uint32_t index;

    for (index = 0U; index < test_count; index++)
    {
        LampCommand_t actual_command;

        actual_command =
            LampLogic_GetCommand(test_cases[index].input_status);

        if (actual_command != test_cases[index].expected_command)
        {
            return 0U;
        }
    }

    return 1U;
}
