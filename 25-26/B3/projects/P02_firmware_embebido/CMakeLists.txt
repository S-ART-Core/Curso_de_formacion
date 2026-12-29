cmake_minimum_required(VERSION 3.16)
set(B3_TARGET "HOST" CACHE STRING "Destino de compilacion: HOST o PICO")

if(B3_TARGET STREQUAL "PICO")
    include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)
endif()

project(P02_firmware_embebido C)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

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

set(P01_CORE_DIR "" CACHE PATH "Directorio con las implementaciones .c de p01_core (por defecto reutiliza P01)")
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
target_include_directories(p01_core PUBLIC "${B3_COMMON_DIR}/p01_core" "${B3_COMMON_DIR}/hal")

if(B3_TARGET STREQUAL "HOST")
    add_executable(test_p02_host
        src/p02_app.c
        src/hal_mock.c
        tests/test_p02_host.c
    )
    target_include_directories(test_p02_host PRIVATE src "${B3_COMMON_DIR}/hal" "${B3_COMMON_DIR}/p01_core")
    target_link_libraries(test_p02_host PRIVATE p01_core)
    target_compile_options(test_p02_host PRIVATE -Wall -Wextra -Werror -fsanitize=address,undefined)
    target_link_options(test_p02_host PRIVATE -fsanitize=address,undefined)
    enable_testing()
    add_test(NAME p02_host_tests COMMAND test_p02_host)
else()
    pico_sdk_init()
    add_executable(p02_pico src/main_pico.c src/p02_app.c src/hal_pico.c)
    target_include_directories(p02_pico PRIVATE src "${B3_COMMON_DIR}/hal" "${B3_COMMON_DIR}/p01_core")
    target_link_libraries(p02_pico PRIVATE p01_core pico_stdlib hardware_adc hardware_i2c hardware_pwm hardware_uart)
    pico_add_extra_outputs(p02_pico)
endif()
