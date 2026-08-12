#ifndef CAN_SIGNALS_H
#define CAN_SIGNALS_H

#include <stdint.h>

#define CAN_FLAG_IGNITION_ON    (1U << 0U)
#define CAN_FLAG_LEFT_REQUEST   (1U << 1U)
#define CAN_FLAG_RIGHT_REQUEST  (1U << 2U)
#define CAN_FLAG_HAZARD_REQUEST (1U << 3U)

typedef enum
{
    CAN_SIGNALS_OK = 0,
    CAN_SIGNALS_ERROR_NULL_POINTER,
    CAN_SIGNALS_ERROR_INVALID_DLC
} CanSignalsResult_t;

typedef struct
{
    uint16_t engine_speed_rpm;
    int16_t coolant_temperature_c;
    uint32_t vehicle_status;
} CanVehicleData_t;

CanSignalsResult_t CanSignals_DecodeVehicle(
    const uint8_t *data,
    uint8_t dlc,
    CanVehicleData_t *decoded);

#endif /* CAN_SIGNALS_H */
