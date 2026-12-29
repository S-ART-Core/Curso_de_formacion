cmake_minimum_required(VERSION 3.16)
project(B3_FreeRTOS_Examples C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

set(FREERTOS_KERNEL_PATH "" CACHE PATH "Path to FreeRTOS-Kernel source tree")
if(NOT FREERTOS_KERNEL_PATH)
    if(DEFINED ENV{FREERTOS_KERNEL_PATH} AND EXISTS "$ENV{FREERTOS_KERNEL_PATH}/tasks.c")
        set(FREERTOS_KERNEL_PATH "$ENV{FREERTOS_KERNEL_PATH}")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../../build/toolchain/FreeRTOS-Kernel/tasks.c")
        set(FREERTOS_KERNEL_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../../build/toolchain/FreeRTOS-Kernel")
    endif()
endif()

add_library(freertos_posix STATIC
    ${FREERTOS_KERNEL_PATH}/tasks.c
    ${FREERTOS_KERNEL_PATH}/queue.c
    ${FREERTOS_KERNEL_PATH}/list.c
    ${FREERTOS_KERNEL_PATH}/stream_buffer.c
    ${FREERTOS_KERNEL_PATH}/portable/MemMang/heap_3.c
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/port.c
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c
)
target_include_directories(freertos_posix PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../../projects/P03_firmware_freertos/config_posix
    ${FREERTOS_KERNEL_PATH}/include
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix
    ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/utils
)
target_compile_definitions(freertos_posix PUBLIC _GNU_SOURCE projCOVERAGE_TEST=0)
target_link_libraries(freertos_posix PUBLIC Threads::Threads)

enable_testing()
set(EXAMPLES
    ex01_single_task
    ex02_two_periods
    ex03_priorities
    ex04_periodic_delay
    ex05_shared_race
    ex06_mutex
    ex07_binary_sem
    ex08_counting_sem
    ex09_queue_prod_cons
    ex10_queue_saturation
    ex11_message_buffer
    ex12_task_notify
    ex13_from_isr_pattern
    ex14_integrated_pipeline
)

foreach(ex ${EXAMPLES})
    add_executable(${ex} ${ex}.c)
    target_link_libraries(${ex} PRIVATE freertos_posix)
    target_compile_options(${ex} PRIVATE -Wall -Wextra)
    add_test(NAME freertos_${ex} COMMAND ${ex})
    set_tests_properties(freertos_${ex} PROPERTIES TIMEOUT 10)
endforeach()
