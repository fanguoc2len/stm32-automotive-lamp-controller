/*
 * vehicle_status.h
 *
 *  Created on: Jul 24, 2026
 *      Author: Admin
 */

#ifndef INC_VEHICLE_STATUS_H_
#define INC_VEHICLE_STATUS_H_

#include <stdint.h>

#define STATUS_IGNITION_ON (1U << 0)
#define STATUS_LEFT_REQUEST (1U << 1)
#define STATUS_RIGHT_REQUEST (1U << 3)
#define STATUS_HAZARD_REQUEST (1U << 2)

typedef enum{
	VEHICLE_STATUS_OK = 0,
	VEHICLE_STATUS_ERROR_NULL_POINTER
}VehicleStatusResult_t;

VehicleStatusResult_t VehicleStatus_Set(uint32_t *status, uint32_t mask);
VehicleStatusResult_t VehicleStatus_Clear(uint32_t *status, uint32_t mask);
VehicleStatusResult_t VehicleStatus_Toggle(uint32_t *status,uint32_t mask);
uint8_t VehicleStatus_IsSet(uint32_t status, uint32_t mask);

#endif /* INC_VEHICLE_STATUS_H_ */
