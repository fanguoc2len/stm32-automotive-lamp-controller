#ifndef VEHICLE_STATUS_H
#define VEHICLE_STATUS_H

#include <stdint.h>

#define STATUS_IGNITION_ON    (1UL << 0U)
#define STATUS_LEFT_REQUEST   (1UL << 1U)
#define STATUS_HAZARD_REQUEST (1UL << 2U)
#define STATUS_RIGHT_REQUEST  (1UL << 3U)

typedef enum
{
    VEHICLE_STATUS_OK = 0,
    VEHICLE_STATUS_ERROR_NULL_POINTER
} VehicleStatusResult_t;

VehicleStatusResult_t VehicleStatus_Set(uint32_t *status, uint32_t mask);
VehicleStatusResult_t VehicleStatus_Clear(uint32_t *status, uint32_t mask);
VehicleStatusResult_t VehicleStatus_Toggle(uint32_t *status, uint32_t mask);
uint8_t VehicleStatus_IsSet(uint32_t status, uint32_t mask);

#endif /* VEHICLE_STATUS_H */
