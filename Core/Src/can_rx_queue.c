#include "can_rx_queue.h"

#include <stddef.h>

void CanRxQueue_Init(CanRxQueue_t *queue)
{
    if (queue != NULL)
    {
        queue->write_index = 0U;
        queue->read_index = 0U;
        queue->overflow_count = 0U;
    }
}

bool CanRxQueue_PushFromISR(
    CanRxQueue_t *queue,
    const CanFrame_t *frame)
{
    bool pushed = false;

    if ((queue != NULL) && (frame != NULL))
    {
        uint8_t next_write =
            (uint8_t)((queue->write_index + 1U) %
                      CAN_RX_QUEUE_SIZE);

        if (next_write != queue->read_index)
        {
            queue->frames[queue->write_index] = *frame;
            queue->write_index = next_write;
            pushed = true;
        }
        else
        {
            queue->overflow_count++;
        }
    }

    return pushed;
}

bool CanRxQueue_Pop(
    CanRxQueue_t *queue,
    CanFrame_t *frame)
{
    bool popped = false;

    if ((queue != NULL) && (frame != NULL))
    {
        if (queue->read_index != queue->write_index)
        {
            *frame = queue->frames[queue->read_index];

            queue->read_index =
                (uint8_t)((queue->read_index + 1U) %
                          CAN_RX_QUEUE_SIZE);

            popped = true;
        }
    }

    return popped;
}
