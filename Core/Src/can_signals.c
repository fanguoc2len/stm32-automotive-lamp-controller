#include "can_signals.h"

#include "app_config.h"
#include "vehicle_status.h"

#include <stddef.h>

CanSignalsResult_t CanSignals_DecodeVehicle(
    const uint8_t *data,
    uint8_t dlc,
    CanVehicleData_t *decoded)
{
    uint16_t rpm_raw;
    uint8_t flags;

    if ((data == NULL) || (decoded == NULL))
    {
        return CAN_SIGNALS_ERROR_NULL_POINTER;
    }

    if (dlc != APP_VEHICLE_STATUS_DLC)
    {
        return CAN_SIGNALS_ERROR_INVALID_DLC;
    }

    rpm_raw = (uint16_t)data[0] |
              ((uint16_t)data[1] << 8U);

    decoded->engine_speed_rpm = (uint16_t)(rpm_raw / 4U);
    decoded->coolant_temperature_c = (int16_t)data[2] - 40;

    flags = data[3];
    decoded->vehicle_status = 0U;

    if ((flags & CAN_FLAG_IGNITION_ON) != 0U)
    {
        decoded->vehicle_status |= STATUS_IGNITION_ON;
    }

    if ((flags & CAN_FLAG_LEFT_REQUEST) != 0U)
    {
        decoded->vehicle_status |= STATUS_LEFT_REQUEST;
    }

    if ((flags & CAN_FLAG_RIGHT_REQUEST) != 0U)
    {
        decoded->vehicle_status |= STATUS_RIGHT_REQUEST;
    }

    if ((flags & CAN_FLAG_HAZARD_REQUEST) != 0U)
    {
        decoded->vehicle_status |= STATUS_HAZARD_REQUEST;
    }

    return CAN_SIGNALS_OK;
}
