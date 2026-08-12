#ifndef VEHICLE_MONITOR_H
#define VEHICLE_MONITOR_H

#include <stdint.h>

typedef struct
{
    uint32_t status;
    uint32_t last_message_tick;
    uint8_t message_received;
} VehicleMonitor_t;

void VehicleMonitor_Init(VehicleMonitor_t *monitor);

void VehicleMonitor_Accept(
    VehicleMonitor_t *monitor,
    uint32_t status,
    uint32_t now);

uint8_t VehicleMonitor_IsFresh(
    const VehicleMonitor_t *monitor,
    uint32_t now);

uint32_t VehicleMonitor_GetSafeStatus(
    const VehicleMonitor_t *monitor,
    uint32_t now);

#endif /* VEHICLE_MONITOR_H */
