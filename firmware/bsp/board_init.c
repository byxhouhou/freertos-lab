#include "board_init.h"

#include "FreeRTOS.h"
#include "task.h"

uint32_t SystemCoreClock = 600000000U;

void Board_Init(void)
{
    /*
     * Porting hook:
     * - BOARD_ConfigMPU()
     * - BOARD_InitBootPins()
     * - BOARD_InitBootClocks()
     * - BOARD_InitDebugConsole()
     *
     * Keep vendor SDK calls here so application services stay platform-neutral.
     */
}

void Board_StartScheduler(void)
{
    vTaskStartScheduler();
}

void vApplicationMallocFailedHook(void)
{
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}

void vApplicationStackOverflowHook(TaskHandle_t task, char *task_name)
{
    (void)task;
    (void)task_name;
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}

void vAssertCalled(const char *file, int line)
{
    (void)file;
    (void)line;
    taskDISABLE_INTERRUPTS();
    for (;;) {
    }
}
