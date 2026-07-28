#include "vehicle_status.h"

#include <stddef.h>

VehicleStatusResult_t VehicleStatus_Set(uint32_t *status,
                                        uint32_t mask)
{
    if (status == NULL)
    {
        return VEHICLE_STATUS_ERROR_NULL_POINTER;
    }

    *status |= mask;

    return VEHICLE_STATUS_OK;
}

VehicleStatusResult_t VehicleStatus_Clear(uint32_t *status,
                                          uint32_t mask)
{
    if (status == NULL)
    {
        return VEHICLE_STATUS_ERROR_NULL_POINTER;
    }

    *status &= ~mask;

    return VEHICLE_STATUS_OK;
}

VehicleStatusResult_t VehicleStatus_Toggle(uint32_t *status,
                                           uint32_t mask)
{
    if (status == NULL)
    {
        return VEHICLE_STATUS_ERROR_NULL_POINTER;
    }

    *status ^= mask;

    return VEHICLE_STATUS_OK;
}

uint8_t VehicleStatus_IsSet(uint32_t status, uint32_t mask)
{
    if ((status & mask) != 0U)
    {
        return 1U;
    }

    return 0U;
}
