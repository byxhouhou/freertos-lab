#ifndef UART_RX_SERVICE_H
#define UART_RX_SERVICE_H

#include <stdint.h>

#include "FreeRTOS.h"
#include "queue.h"

typedef struct UartRxStats
{
    uint32_t bytes_received;
    uint32_t queue_overflow;
    uint32_t irq_errors;
} UartRxStats;

QueueHandle_t UartRxService_Init(void);
void UartRxService_OnByteFromIsr(uint8_t byte);
UartRxStats UartRxService_GetStats(void);

#endif

