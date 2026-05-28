#include "parser_task.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "app_config.h"
#include "event_groups.h"
#include "queue.h"
#include "task.h"

typedef enum ParserState
{
    PARSER_WAIT_SOF,
    PARSER_WAIT_LENGTH,
    PARSER_READ_PAYLOAD,
    PARSER_WAIT_CHECKSUM,
} ParserState;

typedef struct ParserContext
{
    QueueHandle_t uart_rx_queue;
    EventGroupHandle_t system_events;
    ParserState state;
    uint8_t frame[APP_UART_FRAME_MAX_LENGTH];
    uint8_t expected_length;
    uint8_t index;
    uint32_t frames_ok;
    uint32_t checksum_errors;
    uint32_t length_errors;
} ParserContext;

static ParserContext g_parser;

static uint8_t Parser_Checksum(const uint8_t *data, size_t length)
{
    uint8_t checksum = 0U;
    for (size_t i = 0; i < length; i++) {
        checksum ^= data[i];
    }
    return checksum;
}

static void Parser_OnFrame(ParserContext *ctx)
{
    ctx->frames_ok++;
    xEventGroupSetBits(ctx->system_events, APP_EVENT_UART_FRAME_READY);
}

static void Parser_ConsumeByte(ParserContext *ctx, uint8_t byte)
{
    switch (ctx->state) {
    case PARSER_WAIT_SOF:
        if (byte == 0x7EU) {
            ctx->state = PARSER_WAIT_LENGTH;
            ctx->index = 0U;
        }
        break;

    case PARSER_WAIT_LENGTH:
        if ((byte == 0U) || (byte > APP_UART_FRAME_MAX_LENGTH)) {
            ctx->length_errors++;
            ctx->state = PARSER_WAIT_SOF;
            break;
        }
        ctx->expected_length = byte;
        ctx->state = PARSER_READ_PAYLOAD;
        break;

    case PARSER_READ_PAYLOAD:
        ctx->frame[ctx->index++] = byte;
        if (ctx->index >= ctx->expected_length) {
            ctx->state = PARSER_WAIT_CHECKSUM;
        }
        break;

    case PARSER_WAIT_CHECKSUM:
        if (Parser_Checksum(ctx->frame, ctx->expected_length) == byte) {
            Parser_OnFrame(ctx);
        } else {
            ctx->checksum_errors++;
        }
        ctx->state = PARSER_WAIT_SOF;
        break;

    default:
        ctx->state = PARSER_WAIT_SOF;
        break;
    }
}

static void ParserTask_Run(void *argument)
{
    ParserContext *ctx = (ParserContext *)argument;
    uint8_t byte;

    for (;;) {
        if (xQueueReceive(ctx->uart_rx_queue, &byte, portMAX_DELAY) == pdPASS) {
            Parser_ConsumeByte(ctx, byte);
        }
    }
}

void ParserTask_Create(const ParserTaskConfig *config)
{
    configASSERT(config != NULL);
    configASSERT(config->uart_rx_queue != NULL);
    configASSERT(config->system_events != NULL);

    g_parser.uart_rx_queue = config->uart_rx_queue;
    g_parser.system_events = config->system_events;
    g_parser.state = PARSER_WAIT_SOF;

    BaseType_t ok = xTaskCreate(ParserTask_Run,
                                "parser",
                                APP_UART_PARSER_TASK_STACK,
                                &g_parser,
                                APP_TASK_PRIORITY_HIGH,
                                NULL);
    configASSERT(ok == pdPASS);
}

