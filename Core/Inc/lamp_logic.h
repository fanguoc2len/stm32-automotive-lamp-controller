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

LampCommand_t LampLogic_GetCommand(uint32_t vehicle_status);
uint8_t LampLogic_RunSelfTest(void);

#endif /* LAMP_LOGIC_H */
