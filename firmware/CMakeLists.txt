cmake_minimum_required(VERSION 3.20)

project(freertos_imxrt1052_lab C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(MCUX_SDK_PATH "$ENV{MCUX_SDK_PATH}" CACHE PATH "Path to MCUXpresso SDK")
set(FREERTOS_KERNEL_PATH "$ENV{FREERTOS_KERNEL_PATH}" CACHE PATH "Path to FreeRTOS Kernel")

add_executable(${PROJECT_NAME}
    app/main.c
    app/parser_task.c
    app/rtos_objects_demo.c
    app/uart_rx_service.c
    bsp/board_init.c
    platform/imxrt1052_uart_port.c
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        include
        include/app
        include/bsp
        include/platform
)

if(FREERTOS_KERNEL_PATH AND EXISTS "${FREERTOS_KERNEL_PATH}/include/FreeRTOS.h")
    target_sources(${PROJECT_NAME}
        PRIVATE
            ${FREERTOS_KERNEL_PATH}/tasks.c
            ${FREERTOS_KERNEL_PATH}/queue.c
            ${FREERTOS_KERNEL_PATH}/timers.c
            ${FREERTOS_KERNEL_PATH}/event_groups.c
            ${FREERTOS_KERNEL_PATH}/list.c
            ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM7/r0p1/port.c
            ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_4.c
    )
    target_include_directories(${PROJECT_NAME}
        PRIVATE
            ${FREERTOS_KERNEL_PATH}/include
            ${FREERTOS_KERNEL_PATH}/portable/GCC/ARM_CM7/r0p1
    )
else()
    message(WARNING "FREERTOS_KERNEL_PATH is not set or invalid. Configure it before building firmware.")
endif()

if(MCUX_SDK_PATH)
    target_include_directories(${PROJECT_NAME} PRIVATE ${MCUX_SDK_PATH})
endif()

target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        CPU_MIMXRT1052DVL5B
)
