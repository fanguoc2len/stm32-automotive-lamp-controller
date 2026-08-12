#include "app_config.h"
#include "can_rx_queue.h"
#include "can_signals.h"
#include "lamp_logic.h"
#include "vehicle_monitor.h"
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
                         (unsigned long)expected_value,                    \
                         (unsigned long)actual_value);                     \
        }                                                                  \
    } while (0)

static LampCommand_t ExpectedCommand(uint32_t status)
{
    uint8_t ignition = ((status & STATUS_IGNITION_ON) != 0U) ? 1U : 0U;
    uint8_t left = ((status & STATUS_LEFT_REQUEST) != 0U) ? 1U : 0U;
    uint8_t right = ((status & STATUS_RIGHT_REQUEST) != 0U) ? 1U : 0U;
    uint8_t hazard = ((status & STATUS_HAZARD_REQUEST) != 0U) ? 1U : 0U;

    if ((hazard != 0U) || ((left != 0U) && (right != 0U)))
    {
        return LAMP_COMMAND_HAZARD;
    }
    if (ignition == 0U)
    {
        return LAMP_COMMAND_OFF;
    }
    if (left != 0U)
    {
        return LAMP_COMMAND_LEFT;
    }
    if (right != 0U)
    {
        return LAMP_COMMAND_RIGHT;
    }
    return LAMP_COMMAND_OFF;
}

static void Test_CommandArbitration(void)
{
    uint32_t status;

    for (status = 0U; status < 16U; status++)
    {
        CHECK_EQUAL(ExpectedCommand(status), LampLogic_GetCommand(status));
    }
}

static void Test_LampTimingAndTransitions(void)
{
    LampController_t controller;
    LampOutputs_t outputs = {0U, 0U};
    const uint32_t left_status = STATUS_IGNITION_ON | STATUS_LEFT_REQUEST;
    const uint32_t right_status = STATUS_IGNITION_ON | STATUS_RIGHT_REQUEST;

    LampController_Init(&controller, 10U);
    LampController_Update(&controller, left_status, 1U, 10U, &outputs);
    CHECK_EQUAL(1U, outputs.left_on);
    CHECK_EQUAL(0U, outputs.right_on);

    LampController_Update(&controller, left_status, 1U, 509U, &outputs);
    CHECK_EQUAL(1U, outputs.left_on);
    LampController_Update(&controller, left_status, 1U, 510U, &outputs);
    CHECK_EQUAL(0U, outputs.left_on);
    LampController_Update(&controller, left_status, 1U, 1010U, &outputs);
    CHECK_EQUAL(1U, outputs.left_on);

    /* Active-to-active transitions keep the common phase synchronized. */
    LampController_Update(&controller, right_status, 1U, 1011U, &outputs);
    CHECK_EQUAL(0U, outputs.left_on);
    CHECK_EQUAL(1U, outputs.right_on);

    LampController_Update(
        &controller,
        STATUS_HAZARD_REQUEST,
        1U,
        1510U,
        &outputs);
    CHECK_EQUAL(outputs.left_on, outputs.right_on);
    CHECK_EQUAL(0U, outputs.left_on);

    /* A delayed task catches up without accumulating timing drift. */
    LampController_Update(
        &controller,
        STATUS_HAZARD_REQUEST,
        1U,
        3010U,
        &outputs);
    CHECK_EQUAL(1U, outputs.left_on);
    CHECK_EQUAL(1U, outputs.right_on);

    LampController_Update(&controller, left_status, 0U, 3011U, &outputs);
    CHECK_EQUAL(0U, outputs.left_on);
    CHECK_EQUAL(0U, outputs.right_on);
    CHECK_EQUAL(LAMP_COMMAND_OFF, controller.command);
}

static void Test_LampTickWraparound(void)
{
    LampController_t controller;
    LampOutputs_t outputs = {0U, 0U};
    uint32_t start = UINT32_MAX - 200U;
    uint32_t after_wrap = start + APP_LAMP_BLINK_HALF_PERIOD_MS;

    LampController_Init(&controller, start);
    LampController_Update(
        &controller,
        STATUS_HAZARD_REQUEST,
        1U,
        start,
        &outputs);
    CHECK_EQUAL(1U, outputs.left_on);

    LampController_Update(
        &controller,
        STATUS_HAZARD_REQUEST,
        1U,
        after_wrap,
        &outputs);
    CHECK_EQUAL(0U, outputs.left_on);
    CHECK_EQUAL(0U, outputs.right_on);
}

static void Test_VehicleMonitor(void)
{
    VehicleMonitor_t monitor;

    VehicleMonitor_Init(&monitor);
    CHECK_EQUAL(0U, VehicleMonitor_IsFresh(&monitor, 0U));
    CHECK_EQUAL(0U, VehicleMonitor_GetSafeStatus(&monitor, 0U));

    VehicleMonitor_Accept(&monitor, STATUS_HAZARD_REQUEST, 1000U);
    CHECK_EQUAL(1U, VehicleMonitor_IsFresh(&monitor, 1099U));
    CHECK_EQUAL(STATUS_HAZARD_REQUEST,
                VehicleMonitor_GetSafeStatus(&monitor, 1099U));
    CHECK_EQUAL(0U, VehicleMonitor_IsFresh(&monitor, 1100U));
    CHECK_EQUAL(0U, VehicleMonitor_GetSafeStatus(&monitor, 1100U));

    VehicleMonitor_Accept(&monitor, STATUS_LEFT_REQUEST, UINT32_MAX - 50U);
    CHECK_EQUAL(1U, VehicleMonitor_IsFresh(&monitor, 20U));
    CHECK_EQUAL(0U, VehicleMonitor_IsFresh(&monitor, 49U));
}

static void Test_CanDecode(void)
{
    static const uint8_t frame[4] = {0x40U, 0x1FU, 0x64U, 0x0FU};
    static const uint8_t limits[4] = {0xFFU, 0xFFU, 0x00U, 0x00U};
    CanVehicleData_t decoded = {0U, 0, 0U};

    CHECK_EQUAL(CAN_SIGNALS_ERROR_NULL_POINTER,
                CanSignals_DecodeVehicle(NULL, 4U, &decoded));
    CHECK_EQUAL(CAN_SIGNALS_ERROR_NULL_POINTER,
                CanSignals_DecodeVehicle(frame, 4U, NULL));
    CHECK_EQUAL(CAN_SIGNALS_ERROR_INVALID_DLC,
                CanSignals_DecodeVehicle(frame, 3U, &decoded));
    CHECK_EQUAL(CAN_SIGNALS_ERROR_INVALID_DLC,
                CanSignals_DecodeVehicle(frame, 5U, &decoded));
    CHECK_EQUAL(CAN_SIGNALS_OK,
                CanSignals_DecodeVehicle(frame, 4U, &decoded));
    CHECK_EQUAL(2000U, decoded.engine_speed_rpm);
    CHECK_EQUAL(60U, decoded.coolant_temperature_c);
    CHECK_EQUAL(STATUS_IGNITION_ON | STATUS_LEFT_REQUEST |
                STATUS_RIGHT_REQUEST | STATUS_HAZARD_REQUEST,
                decoded.vehicle_status);

    CHECK_EQUAL(CAN_SIGNALS_OK,
                CanSignals_DecodeVehicle(limits, 4U, &decoded));
    CHECK_EQUAL(16383U, decoded.engine_speed_rpm);
    CHECK_EQUAL((uint32_t)(int32_t)-40, (uint32_t)(int32_t)decoded.coolant_temperature_c);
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
    CHECK_EQUAL(1U, VehicleStatus_IsSet(status, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(VEHICLE_STATUS_OK,
                VehicleStatus_Toggle(&status, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(0U, VehicleStatus_IsSet(status, STATUS_LEFT_REQUEST));
    CHECK_EQUAL(VEHICLE_STATUS_OK,
                VehicleStatus_Clear(&status, STATUS_IGNITION_ON));
    CHECK_EQUAL(0U, status);
}

static void Test_CanRxQueue(void)
{
    CanRxQueue_t queue;
    CanFrame_t input = {0U, 0U, {0U}};
    CanFrame_t output = {0U, 0U, {0U}};
    uint32_t index;

    CanRxQueue_Init(&queue);
    CHECK_EQUAL(0U, queue.write_index);
    CHECK_EQUAL(0U, queue.read_index);
    CHECK_EQUAL(0U, queue.overflow_count);

    for (index = 0U; index < (CAN_RX_QUEUE_SIZE - 1U); index++)
    {
        input.id = 0x100U + index;
        input.data[0] = (uint8_t)index;
        CHECK_EQUAL(1U, CanRxQueue_PushFromISR(&queue, &input));
    }

    CHECK_EQUAL(0U, CanRxQueue_PushFromISR(&queue, &input));
    CHECK_EQUAL(1U, queue.overflow_count);

    for (index = 0U; index < (CAN_RX_QUEUE_SIZE - 1U); index++)
    {
        CHECK_EQUAL(1U, CanRxQueue_Pop(&queue, &output));
        CHECK_EQUAL(0x100U + index, output.id);
        CHECK_EQUAL(index, output.data[0]);
    }

    CHECK_EQUAL(0U, CanRxQueue_Pop(&queue, &output));
    CanRxQueue_Init(NULL);
    CHECK_EQUAL(0U, CanRxQueue_PushFromISR(NULL, &input));
    CHECK_EQUAL(0U, CanRxQueue_PushFromISR(&queue, NULL));
    CHECK_EQUAL(0U, CanRxQueue_Pop(NULL, &output));
    CHECK_EQUAL(0U, CanRxQueue_Pop(&queue, NULL));
}

int main(void)
{
    Test_CommandArbitration();
    Test_LampTimingAndTransitions();
    Test_LampTickWraparound();
    Test_VehicleMonitor();
    Test_CanDecode();
    Test_VehicleStatusApi();
    Test_CanRxQueue();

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
