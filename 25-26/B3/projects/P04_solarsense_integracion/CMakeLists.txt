cmake_minimum_required(VERSION 3.16)
project(P04_solarsense_integracion C)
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
target_include_directories(p01_core PUBLIC "${B3_COMMON_DIR}/p01_core" "${B3_COMMON_DIR}/hal")

add_library(solarsense_icd STATIC "${B3_COMMON_DIR}/solarsense/solarsense_icd.c")
target_include_directories(solarsense_icd PUBLIC "${B3_COMMON_DIR}/solarsense" "${B3_COMMON_DIR}/hal" "${B3_COMMON_DIR}/p01_core")
target_link_libraries(solarsense_icd PUBLIC m)

add_executable(test_p04_icd tests/test_p04_icd_suite.c)
target_link_libraries(test_p04_icd PRIVATE solarsense_icd p01_core)
target_compile_options(test_p04_icd PRIVATE -Wall -Wextra -Werror -fsanitize=address,undefined)
target_link_options(test_p04_icd PRIVATE -fsanitize=address,undefined)

enable_testing()
add_test(NAME p04_icd_15_tests COMMAND test_p04_icd)
