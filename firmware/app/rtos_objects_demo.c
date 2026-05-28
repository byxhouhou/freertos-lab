#include "rtos_objects_demo.h"

#include <stdint.h>

#include "FreeRTOS.h"
#include "app_config.h"
#include "event_groups.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include "timers.h"

static QueueHandle_t g_demo_queue;
static SemaphoreHandle_t g_binary_sem;
static SemaphoreHandle_t g_mutex;
static TimerHandle_t g_periodic_timer;
static EventGroupHandle_t g_demo_events;
static uint32_t g_shared_counter;

static void DemoTimer_Callback(TimerHandle_t timer)
{
    (void)timer;
    xSemaphoreGive(g_binary_sem);
}

static void ProducerTask_Run(void *argument)
{
    (void)argument;
    uint32_t value = 0U;

    for (;;) {
        value++;
        (void)xQueueSend(g_demo_queue, &value, pdMS_TO_TICKS(10));
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

static void ConsumerTask_Run(void *argument)
{
    (void)argument;
    uint32_t value;

    for (;;) {
        if (xQueueReceive(g_demo_queue, &value, portMAX_DELAY) == pdPASS) {
            if (xSemaphoreTake(g_mutex, pdMS_TO_TICKS(20)) == pdPASS) {
                g_shared_counter += value;
                xSemaphoreGive(g_mutex);
            }
            xEventGroupSetBits(g_demo_events, APP_EVENT_TBOX_HEARTBEAT);
        }
    }
}

static void EventTask_Run(void *argument)
{
    (void)argument;

    for (;;) {
        (void)xSemaphoreTake(g_binary_sem, portMAX_DELAY);
        (void)xEventGroupWaitBits(g_demo_events,
                                  APP_EVENT_TBOX_HEARTBEAT,
                                  pdTRUE,
                                  pdFALSE,
                                  pdMS_TO_TICKS(50));
    }
}

void RtosObjectsDemo_Create(void)
{
    g_demo_queue = xQueueCreate(8, sizeof(uint32_t));
    g_binary_sem = xSemaphoreCreateBinary();
    g_mutex = xSemaphoreCreateMutex();
    g_demo_events = xEventGroupCreate();
    g_periodic_timer = xTimerCreate("demoTmr",
                                    pdMS_TO_TICKS(1000),
                                    pdTRUE,
                                    NULL,
                                    DemoTimer_Callback);

    configASSERT(g_demo_queue != NULL);
    configASSERT(g_binary_sem != NULL);
    configASSERT(g_mutex != NULL);
    configASSERT(g_demo_events != NULL);
    configASSERT(g_periodic_timer != NULL);

    configASSERT(xTimerStart(g_periodic_timer, 0) == pdPASS);

    configASSERT(xTaskCreate(ProducerTask_Run,
                             "producer",
                             APP_RTOS_DEMO_TASK_STACK,
                             NULL,
                             APP_TASK_PRIORITY_LOW,
                             NULL) == pdPASS);

    configASSERT(xTaskCreate(ConsumerTask_Run,
                             "consumer",
                             APP_RTOS_DEMO_TASK_STACK,
                             NULL,
                             APP_TASK_PRIORITY_NORMAL,
                             NULL) == pdPASS);

    configASSERT(xTaskCreate(EventTask_Run,
                             "events",
                             APP_RTOS_DEMO_TASK_STACK,
                             NULL,
                             APP_TASK_PRIORITY_NORMAL,
                             NULL) == pdPASS);
}

