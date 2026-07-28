/*
 * can_signals.h
 *
 *  Created on: Jul 27, 2026
 *      Author: Admin
 */

#ifndef INC_CAN_SIGNALS_H_
#define INC_CAN_SIGNALS_H_

#include <stdint.h>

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

#endif /* INC_CAN_SIGNALS_H_ */


