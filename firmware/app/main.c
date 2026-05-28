#include "FreeRTOS.h"
#include "event_groups.h"
#include "task.h"

#include "app_config.h"
#include "board_init.h"
#include "parser_task.h"
#include "rtos_objects_demo.h"
#include "uart_port.h"
#include "uart_rx_service.h"

static EventGroupHandle_t g_system_events;

int main(void)
{
    Board_Init();

    g_system_events = xEventGroupCreate();
    configASSERT(g_system_events != NULL);

    QueueHandle_t uart_rx_queue = UartRxService_Init();
    UartPort_Init(UartRxService_OnByteFromIsr);

    ParserTaskConfig parser_config = {
        .uart_rx_queue = uart_rx_queue,
        .system_events = g_system_events,
    };
    ParserTask_Create(&parser_config);

    RtosObjectsDemo_Create();

    Board_StartScheduler();

    for (;;) {
    }
}

