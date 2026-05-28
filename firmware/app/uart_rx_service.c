#include "uart_rx_service.h"

#include "FreeRTOS.h"
#include "app_config.h"
#include "queue.h"
#include "task.h"

static QueueHandle_t g_uart_rx_queue;
static volatile UartRxStats g_stats;

QueueHandle_t UartRxService_Init(void)
{
    g_uart_rx_queue = xQueueCreate(APP_UART_RX_QUEUE_LENGTH, sizeof(uint8_t));
    configASSERT(g_uart_rx_queue != NULL);
    return g_uart_rx_queue;
}

void UartRxService_OnByteFromIsr(uint8_t byte)
{
    BaseType_t higher_priority_task_woken = pdFALSE;

    if (xQueueSendFromISR(g_uart_rx_queue, &byte, &higher_priority_task_woken) == pdPASS) {
        g_stats.bytes_received++;
    } else {
        g_stats.queue_overflow++;
    }

    portYIELD_FROM_ISR(higher_priority_task_woken);
}

UartRxStats UartRxService_GetStats(void)
{
    UartRxStats snapshot;

    taskENTER_CRITICAL();
    snapshot = g_stats;
    taskEXIT_CRITICAL();

    return snapshot;
}

