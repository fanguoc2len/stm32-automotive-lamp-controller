#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

#define APP_VEHICLE_STATUS_CAN_ID       0x321U
#define APP_VEHICLE_STATUS_DLC          4U
#define APP_VEHICLE_MESSAGE_TIMEOUT_MS  100U
#define APP_LAMP_BLINK_HALF_PERIOD_MS   500U
#define APP_CAN_RX_MAX_PER_CYCLE        4U

#define APP_FAULT_CAN_QUEUE_OVERFLOW    (1UL << 0U)
#define APP_FAULT_CAN_DECODE            (1UL << 1U)
#define APP_FAULT_COMM_TIMEOUT          (1UL << 2U)
#define APP_FAULT_CAN_BUS_OFF           (1UL << 3U)

#endif /* APP_CONFIG_H */
