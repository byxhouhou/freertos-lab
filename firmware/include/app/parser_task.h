#ifndef PARSER_TASK_H
#define PARSER_TASK_H

#include "FreeRTOS.h"
#include "event_groups.h"
#include "queue.h"

typedef struct ParserTaskConfig
{
    QueueHandle_t uart_rx_queue;
    EventGroupHandle_t system_events;
} ParserTaskConfig;

void ParserTask_Create(const ParserTaskConfig *config);

#endif

