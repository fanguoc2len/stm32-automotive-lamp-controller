#ifndef CAN_RX_QUEUE_H
#define CAN_RX_QUEUE_H

#include <stdbool.h>
#include <stdint.h>

#define CAN_RX_QUEUE_SIZE    8U
#define CAN_FRAME_DATA_SIZE  8U

typedef struct
{
    uint32_t id;
    uint8_t dlc;
    uint8_t data[CAN_FRAME_DATA_SIZE];
} CanFrame_t;

typedef struct
{
    CanFrame_t frames[CAN_RX_QUEUE_SIZE];

    volatile uint8_t write_index;
    volatile uint8_t read_index;
    volatile uint32_t overflow_count;
} CanRxQueue_t;

void CanRxQueue_Init(CanRxQueue_t *queue);

bool CanRxQueue_PushFromISR(
    CanRxQueue_t *queue,
    const CanFrame_t *frame);

bool CanRxQueue_Pop(
    CanRxQueue_t *queue,
    CanFrame_t *frame);

#endif /* CAN_RX_QUEUE_H */
