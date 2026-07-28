/*
 * can_signals.c
 *
 *  Created on: Jul 27, 2026
 *      Author: Admin
 */

#include "can_signals.h"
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

    if (dlc < 4U)
    {
        return CAN_SIGNALS_ERROR_INVALID_DLC;
    }

    rpm_raw = (uint16_t)data[0] |
              ((uint16_t)data[1] << 8);

    decoded->engine_speed_rpm =
        (uint16_t)(rpm_raw / 4U);

    decoded->coolant_temperature_c =
        (int16_t)data[2] - 40;

    flags = data[3];
    decoded->vehicle_status = 0U;

    if ((flags & (1U << 0)) != 0U)
    {
        decoded->vehicle_status |= STATUS_IGNITION_ON;
    }

    if ((flags & (1U << 1)) != 0U)
    {
        decoded->vehicle_status |= STATUS_LEFT_REQUEST;
    }

    if ((flags & (1U << 2)) != 0U)
    {
        decoded->vehicle_status |= STATUS_RIGHT_REQUEST;
    }

    if ((flags & (1U << 3)) != 0U)
    {
        decoded->vehicle_status |= STATUS_HAZARD_REQUEST;
    }

    return CAN_SIGNALS_OK;
}
