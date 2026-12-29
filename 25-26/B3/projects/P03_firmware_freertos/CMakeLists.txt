cmake_minimum_required(VERSION 3.16)
project(P03_firmware_freertos C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

set(B3_COMMON_DIR "" CACHE PATH "Ruta a B3/common_contracts")
if(NOT B3_COMMON_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../common_contracts/p01_core/sensor_sample.h")
        set(B3_COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../common_contracts")
    elseif(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../../../../common_contracts/p01_core/sensor_sample.h")
        set(B3_COMMON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../../../common_contracts")
    else()
        message(FATAL_ERROR "No se encontro B3/common_contracts; especifica -DB3_COMMON_DIR=<ruta>")
    endif()
endif()

set(P01_CORE_DIR "" CACHE PATH "Directorio con las implementaciones .c de p01_core")
if(NOT P01_CORE_DIR)
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../P01_programacion_c/src/sample_validation.c")
        set(P01_CORE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../P01_programacion_c/src")
    elseif(CMAKE_CURRENT_SOURCE_DIR MATCHES "/students/[^/]+/projects/")
        message(FATAL_ERROR "Falta la implementacion personal de P01 en src/")
    else()
        set(P01_CORE_DIR "${B3_COMMON_DIR}/p01_core")
    endif()
endif()

add_library(p01_core STATIC
    "${P01_CORE_DIR}/sample_validation.c"
    "${P01_CORE_DIR}/sample_stats.c"
    "${P01_CORE_DIR}/cola_circular.c"
    "${P01_CORE_DIR}/telemetry_codec.c"
)
target_include_directories(p01_core PUBLIC
    "${B3_COMMON_DIR}/p01_core"
    "${B3_COMMON_DIR}/hal"
)

# 1. Host concurrency test (pthreads — NOT FreeRTOS execution)
add_executable(test_p03_host tests/test_p03_concurrent_host.c)
target_link_libraries(test_p03_host PRIVATE p01_core Threads::Threads)
target_compile_options(test_p03_host PRIVATE -Wall -Wextra -Werror -fsanitize=address,undefined)
target_link_options(test_p03_host PRIVATE -fsanitize=address,undefined)

enable_testing()
add_test(NAME p03_concurrent_host_tests COMMAND test_p03_host)

# 2. Genuine FreeRTOS-Kernel V11.1.0 POSIX target (MXGS case study)
set(FREERTOS_KERNEL_PATH "" CACHE PATH "Ruta al arbol fuente de FreeRTOS-Kernel")
if(NOT FREERTOS_KERNEL_PATH)
    if(DEFINED ENV{FREERTOS_KERNEL_PATH} AND EXISTS "$ENV{FREERTOS_KERNEL_PATH}/tasks.c")
        set(FREERTOS_KERNEL_PATH "$ENV{FREERTOS_KERNEL_PATH}")
    endif()
endif()

if(FREERTOS_KERNEL_PATH AND EXISTS "${FREERTOS_KERNEL_PATH}/tasks.c")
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
        ${CMAKE_CURRENT_SOURCE_DIR}/config_posix
        ${FREERTOS_KERNEL_PATH}/include
        ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix
        ${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/Posix/utils
    )
    target_compile_definitions(freertos_posix PUBLIC _GNU_SOURCE projCOVERAGE_TEST=0)
    target_link_libraries(freertos_posix PUBLIC Threads::Threads)

    add_executable(test_mxgs_freertos
        tests/test_mxgs_freertos.c
        "${B3_COMMON_DIR}/mxgs_detector/mxgs_detector.c"
        "${B3_COMMON_DIR}/flight_utils/clock_host.c"
    )
    target_include_directories(test_mxgs_freertos PRIVATE
        "${B3_COMMON_DIR}/mxgs_detector"
        "${B3_COMMON_DIR}/flight_utils"
    )
    target_link_libraries(test_mxgs_freertos PRIVATE freertos_posix)
    target_compile_options(test_mxgs_freertos PRIVATE -Wall -Wextra)
    add_test(NAME mxgs_freertos_posix_tests COMMAND test_mxgs_freertos)

    add_executable(mxgs_freertos_app
        src/mxgs_freertos_app.c
        "${B3_COMMON_DIR}/mxgs_detector/mxgs_detector.c"
        "${B3_COMMON_DIR}/flight_utils/clock_host.c"
    )
    target_include_directories(mxgs_freertos_app PRIVATE
        "${B3_COMMON_DIR}/mxgs_detector"
        "${B3_COMMON_DIR}/flight_utils"
    )
    target_link_libraries(mxgs_freertos_app PRIVATE freertos_posix)
    target_compile_options(mxgs_freertos_app PRIVATE -Wall -Wextra)
    add_test(NAME mxgs_freertos_app_demo COMMAND mxgs_freertos_app)

    add_executable(test_negative_fail_detection tests/test_negative_fail_detection.c)
    target_link_libraries(test_negative_fail_detection PRIVATE freertos_posix)
    target_compile_options(test_negative_fail_detection PRIVATE -Wall -Wextra)
    add_test(NAME negative_timeout_must_fail COMMAND test_negative_fail_detection)
    set_tests_properties(negative_timeout_must_fail PROPERTIES WILL_FAIL TRUE TIMEOUT 5)
endif()
