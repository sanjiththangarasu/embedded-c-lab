# Minimum required CMake version
cmake_minimum_required(VERSION 3.16)

# Project information
project(hello_embedded_c
    VERSION 1.0
    DESCRIPTION "My first modular Embedded C project"
    LANGUAGES C
)

# Configure the C language standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# ============================================================
# Compiler warnings
# ============================================================

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall
        -Wextra
        -Werror
        -Wpedantic
    )
endif()

# ============================================================
# Main application
# ============================================================

add_executable(hello_embedded
    src/main.c
    src/message.c
)

target_include_directories(hello_embedded
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# ============================================================
# Unity configuration
# ============================================================

set(UNITY_DIR "$ENV{HOME}/tools/Unity"
    CACHE PATH "Path to Unity framework source"
)

if(NOT EXISTS "${UNITY_DIR}/src/unity.c")
    message(FATAL_ERROR "Unity not found: ${UNITY_DIR}")
endif()

add_library(unity STATIC
    "${UNITY_DIR}/src/unity.c"
)

target_include_directories(unity PUBLIC
    "${UNITY_DIR}/src"
)

# ============================================================
# CMock configuration
# ============================================================

set(CMOCK_DIR "$ENV{HOME}/tools/CMock"
    CACHE PATH "Path to CMock framework source"
)

if(NOT EXISTS "${CMOCK_DIR}/src/cmock.c")
    message(FATAL_ERROR "CMock not found: ${CMOCK_DIR}")
endif()

find_package(Ruby REQUIRED)

add_library(cmock STATIC
    "${CMOCK_DIR}/src/cmock.c"
)

target_include_directories(cmock PUBLIC
    "${CMOCK_DIR}/src"
)

target_link_libraries(cmock PUBLIC unity)

# ============================================================
# Automatic CMock mock generation
# ============================================================

set(CMOCK_GENERATED_DIR "${PROJECT_SOURCE_DIR}/tests/mocks")

set(CMOCK_GENERATED_SOURCE
    "${CMOCK_GENERATED_DIR}/Mocksensor.c"
)

set(CMOCK_GENERATED_HEADER
    "${CMOCK_GENERATED_DIR}/Mocksensor.h"
)

file(MAKE_DIRECTORY "${CMOCK_GENERATED_DIR}")

add_custom_command(
    OUTPUT
        "${CMOCK_GENERATED_SOURCE}"
        "${CMOCK_GENERATED_HEADER}"

    COMMAND
        "${Ruby_EXECUTABLE}"
        "${CMOCK_DIR}/lib/cmock.rb"
        "-o${PROJECT_SOURCE_DIR}/cmock_config.yml"
        "${PROJECT_SOURCE_DIR}/include/sensor.h"

    DEPENDS
        "${PROJECT_SOURCE_DIR}/include/sensor.h"
        "${PROJECT_SOURCE_DIR}/cmock_config.yml"
        "${CMOCK_DIR}/lib/cmock.rb"

    WORKING_DIRECTORY
        "${PROJECT_SOURCE_DIR}"

    COMMENT "Generating sensor mocks with CMock"

    VERBATIM
)

add_custom_target(generate_sensor_mock
    DEPENDS
        "${CMOCK_GENERATED_SOURCE}"
        "${CMOCK_GENERATED_HEADER}"
)

# ============================================================
# Math utilities library
# ============================================================

add_library(math_utils STATIC
    src/math_utils.c
)

target_include_directories(math_utils PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)

# ============================================================
# Math utilities unit tests
# ============================================================

add_executable(test_math_utils
    tests/test_math_utils.c
)

target_link_libraries(test_math_utils
    PRIVATE
        math_utils
        unity
)

# ============================================================
# Sensor service library
# ============================================================

add_library(sensor_service STATIC
    src/sensor_service.c
)

target_include_directories(sensor_service PUBLIC
    "${PROJECT_SOURCE_DIR}/include"
)

# ============================================================
# Sensor service unit tests using CMock
# ============================================================

add_executable(test_sensor_service
    tests/test_sensor_service.c
    "${CMOCK_GENERATED_SOURCE}"
)

add_dependencies(test_sensor_service generate_sensor_mock)

target_include_directories(test_sensor_service PRIVATE
    "${CMOCK_GENERATED_DIR}"
)

target_link_libraries(test_sensor_service
    PRIVATE
        sensor_service
        cmock
        unity
)

# ============================================================
# CTest integration
# ============================================================

include(CTest)

if(BUILD_TESTING)
    add_test(
        NAME math_utils_tests
        COMMAND test_math_utils
    )

    add_test(
        NAME sensor_service_tests
        COMMAND test_sensor_service
    )
endif()

# ============================================================
# Cppcheck static analysis
# ============================================================

find_program(CPPCHECK_EXECUTABLE cppcheck)

if(CPPCHECK_EXECUTABLE)
    add_custom_target(static-analysis
        COMMAND ${CPPCHECK_EXECUTABLE}
            --enable=warning,style,performance,portability
            --std=c11
            --language=c
            --error-exitcode=1
            -I ${PROJECT_SOURCE_DIR}/include
            ${PROJECT_SOURCE_DIR}/src
        WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
        COMMENT "Running Cppcheck static analysis"
        VERBATIM
    )
endif()
