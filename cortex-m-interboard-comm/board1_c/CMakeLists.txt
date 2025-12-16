cmake_minimum_required(VERSION 3.10)
project(board1_c LANGUAGES C)

# Set C standard
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

# Toolchain configuration
set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# ARM toolchain
set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)
set(CMAKE_SIZE arm-none-eabi-size)

# Target configuration
set(TARGET_NAME board1_c)
set(CPU cortex-m4)
set(FPU fpv4-sp-d16)
set(FLOAT_ABI hard)

# Include directories
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/shared/inc
)

# Source files
set(SOURCES
    src/main.c
    src/uart.c
    src/protocol.c
    src/system_stm32f4xx.c
    src/startup_stm32f401xe.s
)

# Compiler flags
add_compile_definitions(STM32F401xE)
add_compile_definitions(USE_FULL_ASSERT)

add_compile_options(
    -mcpu=${CPU}
    -mfpu=${FPU}
    -mfloat-abi=${FLOAT_ABI}
    -mthumb
    -ffunction-sections
    -fdata-sections
    -Wall
    -Wextra
    -Wpedantic
    -Werror
    -Og
    -g
    -std=gnu11
)

# Linker flags
add_link_options(
    -mcpu=${CPU}
    -mfpu=${FPU}
    -mfloat-abi=${FLOAT_ABI}
    -mthumb
    -specs=nano.specs
    -specs=nosys.specs
    -Wl,--gc-sections
    -Wl,-Map=${TARGET_NAME}.map
    -T${CMAKE_SOURCE_DIR}/board1_c/STM32F401RETx_FLASH.ld
)

# Executable
add_executable(${TARGET_NAME} ${SOURCES})

# Post-build: Generate hex and bin files
add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex ${TARGET_NAME} ${TARGET_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary ${TARGET_NAME} ${TARGET_NAME}.bin
    COMMAND ${CMAKE_SIZE} ${TARGET_NAME}
    COMMENT "Generating hex and binary files"
)
