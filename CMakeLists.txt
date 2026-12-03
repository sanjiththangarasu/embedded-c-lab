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

# Define the executable and its source files
add_executable(hello_embedded
    src/main.c
    src/message.c
)

# Specify the header file directory
target_include_directories(hello_embedded
    PRIVATE
        ${PROJECT_SOURCE_DIR}/include
)

# Enable compiler warnings
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(hello_embedded
        PRIVATE
            -Wall
            -Wextra
            -Werror
            -Wpedantic
    )
endif()

# Find Cppcheck static analysis tool
find_program(CPPCHECK_EXECUTABLE cppcheck)

# Add static analysis target if Cppcheck is installed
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
