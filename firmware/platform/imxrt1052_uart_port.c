#include "uart_port.h"

#include "FreeRTOS.h"

static UartRxByteCallback g_rx_callback;

void UartPort_Init(UartRxByteCallback rx_callback)
{
    g_rx_callback = rx_callback;

    /*
     * Porting hook for MCUXpresso SDK:
     * - configure LPUART pins in board pinmux
     * - call LPUART_Init()
     * - enable RX interrupt
     * - set NVIC priority compatible with FreeRTOS FromISR APIs
     * - enable the IRQ
     */
}

void UartPort_Write(const uint8_t *data, size_t length)
{
    (void)data;
    (void)length;

    /*
     * Replace with LPUART_WriteBlocking() or an interrupt/DMA backed TX service.
     */
}

void UartPort_IrqHandler(void)
{
    /*
     * In the real IRQ handler:
     * while RX data is available:
     *   uint8_t byte = read data register
     *   g_rx_callback(byte)
     */
    if (g_rx_callback == NULL) {
        return;
    }
}

