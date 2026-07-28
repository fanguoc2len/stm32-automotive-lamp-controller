#include "can_signals.h"
#include "lamp_logic.h"
#include "vehicle_status.h"

#include <stdint.h>
#include <stdio.h>

static uint32_t checks_run = 0U;
static uint32_t checks_failed = 0U;

#define CHECK_EQUAL(expected, actual)                                      \
    do                                                                     \
    {                                                                      \
        uint32_t expected_value = (uint32_t)(expected);                    \
        uint32_t actual_value = (uint32_t)(actual);                        \
        checks_run++;                                                      \
        if (expected_value != actual_value)                                \
        {                                                                  \
            checks_failed++;                                               \
            (void)printf("FAIL %s:%d expected=%lu actual=%lu\n",          \
                         __FILE__,                                         \
                         __LINE__,                                         \
                         (unsigned long)expected_value,                     \
                         (unsigned long)actual_value);                      \
        }                                                                  \
    } while (0)

static void Test_LampCommandArbitration(void)
{
    uint32_t status;

    CHECK_EQUAL(LAMP_COMMAND_OFF, LampLogic_GetCommand(0U));
    CHECK_EQUAL(LAMP_COMMAND_OFF,
                LampLogic_GetCommand(STATUS_IGNITION_ON));
    CHECK_EQUAL(LAMP_COMMAND_LEFT,
                LampLogic_GetCommand(STATUS_IGNITION_ON
                                     | STATUS_LEFT_REQUEST));
    CHECK_EQUAL(LAMP_COMMAND_RIGHT,
                LampLogic_GetCommand(STATUS_IGNITION_ON
                                     | STATUS_RIGHT_REQUEST));
    CHECK_EQUAL(LAMP_COMMAND_HAZARD,
                LampLogic_GetCommand(STATUS_HAZARD_REQUEST));
    CHECK_EQUAL(LAMP_COMMAND_HAZARD,
                LampLogic_GetCommand(STATUS_IGNITION_ON
                                     | STATUS_LEFT_REQUEST
                                     | STATUS_RIGHT_REQUEST));

    status = STATUS_IGNITION_ON
             | STATUS_LEFT_REQUEST
             | STATUS_RIGHT_REQUEST;
    (void)LampLogic_GetCommand(status);
    CHECK_EQUAL(STATUS_IGNITION_ON
                | STATUS_LEFT_REQUEST
                | STATUS_RIGHT_REQUEST,
                status);
    CHECK_EQUAL(1U, LampLogic_RunSelfTest());
}

static void Test_CanSignalDecode(void)
{
    static const uint8_t frame[4] =
    {
        0x40U, 0x1FU, 0x64U, 0x09U
    };
    CanVehicleData_t decoded = { 0U, 0, 0U };

    CHECK_EQUAL(CAN_SIGNALS_ERROR_NULL_POINTER,
                CanSignals_DecodeVehicle(NULL, 4U, &decoded));
    CHECK_EQUAL(CAN_SIGNALS_ERROR_NULL_POINTER,
                CanSignals_DecodeVehicle(frame, 4U, NULL));
    CHECK_EQUAL(CAN_SIGNALS_ERROR_INVALID_DLC,
                CanSignals_DecodeVehicle(frame, 3U, &decoded));
    CHECK_EQUAL(CAN_SIGNALS_OK,
                CanSignals_DecodeVehicle(frame, 4U, &decoded));
    CHECK_EQUAL(2000U, decoded.engine_speed_rpm);
    CHECK_EQUAL(60U, decoded.coolant_temperature_c);
    CHECK_EQUAL(STATUS_IGNITION_ON | STATUS_HAZARD_REQUEST,
                decoded.vehicle_status);
}

static void Test_VehicleStatusApi(void)
{
    uint32_t status = 0U;

    CHECK_EQUAL(VEHICLE_STATUS_ERROR_NULL_POINTER,
                VehicleStatus_Set(NULL, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(VEHICLE_STATUS_ERROR_NULL_POINTER,
                VehicleStatus_Clear(NULL, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(VEHICLE_STATUS_ERROR_NULL_POINTER,
                VehicleStatus_Toggle(NULL, STATUS_LEFT_REQUEST));

    CHECK_EQUAL(VEHICLE_STATUS_OK,
                VehicleStatus_Set(&status, STATUS_IGNITION_ON));
    CHECK_EQUAL(VEHICLE_STATUS_OK,
                VehicleStatus_Set(&status, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(1U, VehicleStatus_IsSet(status, STATUS_IGNITION_ON));
    CHECK_EQUAL(1U, VehicleStatus_IsSet(status, STATUS_LEFT_REQUEST));

    CHECK_EQUAL(VEHICLE_STATUS_OK,
                VehicleStatus_Toggle(&status, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(0U, VehicleStatus_IsSet(status, STATUS_LEFT_REQUEST));

    CHECK_EQUAL(VEHICLE_STATUS_OK,
                VehicleStatus_Clear(&status, STATUS_IGNITION_ON));
    CHECK_EQUAL(0U, status);
}

int main(void)
{
    Test_LampCommandArbitration();
    Test_CanSignalDecode();
    Test_VehicleStatusApi();

    if (checks_failed != 0U)
    {
        (void)printf("%lu of %lu checks failed\n",
                     (unsigned long)checks_failed,
                     (unsigned long)checks_run);
        return 1;
    }

    (void)printf("All %lu application checks passed\n",
                 (unsigned long)checks_run);
    return 0;
}
