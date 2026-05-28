#ifndef UART_PORT_H
#define UART_PORT_H

#include <stddef.h>
#include <stdint.h>

typedef void (*UartRxByteCallback)(uint8_t byte);

void UartPort_Init(UartRxByteCallback rx_callback);
void UartPort_Write(const uint8_t *data, size_t length);
void UartPort_IrqHandler(void);

#endif

