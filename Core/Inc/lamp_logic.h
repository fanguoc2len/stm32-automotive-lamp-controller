#ifndef LAMP_LOGIC_H
#define LAMP_LOGIC_H

#include <stdint.h>

typedef enum
{
    LAMP_COMMAND_OFF = 0,
    LAMP_COMMAND_LEFT,
    LAMP_COMMAND_RIGHT,
    LAMP_COMMAND_HAZARD
} LampCommand_t;

typedef struct
{
    uint8_t left_on;
    uint8_t right_on;
} LampOutputs_t;

typedef struct
{
    LampCommand_t command;
    uint32_t phase_last_tick;
    uint8_t phase_on;
} LampController_t;

LampCommand_t LampLogic_GetCommand(uint32_t vehicle_status);

void LampController_Init(LampController_t *controller, uint32_t now);

void LampController_Update(
    LampController_t *controller,
    uint32_t vehicle_status,
    uint8_t message_is_fresh,
    uint32_t now,
    LampOutputs_t *outputs);

#endif /* LAMP_LOGIC_H */
