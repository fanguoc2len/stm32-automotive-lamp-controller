#include "vehicle_monitor.h"

#include "app_config.h"

#include <stddef.h>

void VehicleMonitor_Init(VehicleMonitor_t *monitor)
{
    if (monitor != NULL)
    {
        monitor->status = 0U;
        monitor->last_message_tick = 0U;
        monitor->message_received = 0U;
    }
}

void VehicleMonitor_Accept(
    VehicleMonitor_t *monitor,
    uint32_t status,
    uint32_t now)
{
    if (monitor != NULL)
    {
        monitor->status = status;
        monitor->last_message_tick = now;
        monitor->message_received = 1U;
    }
}

uint8_t VehicleMonitor_IsFresh(
    const VehicleMonitor_t *monitor,
    uint32_t now)
{
    if ((monitor == NULL) || (monitor->message_received == 0U))
    {
        return 0U;
    }

    if ((uint32_t)(now - monitor->last_message_tick) >=
        APP_VEHICLE_MESSAGE_TIMEOUT_MS)
    {
        return 0U;
    }

    return 1U;
}

uint32_t VehicleMonitor_GetSafeStatus(
    const VehicleMonitor_t *monitor,
    uint32_t now)
{
    return (VehicleMonitor_IsFresh(monitor, now) != 0U)
        ? monitor->status
        : 0U;
}
