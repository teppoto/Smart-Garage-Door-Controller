# Set minimum required version of CMake
cmake_minimum_required(VERSION 3.12)

# Set board type because we are building for PicoW
set(PICO_BOARD pico_w)

# Include build functions from Pico SDK
include($ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake)

# Set name of project (as PROJECT_NAME) and C/C   standards
project(garage_door C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)


# Creates a pico-sdk subdirectory in our project for the libraries
pico_sdk_init()

add_compile_options(-Wall
        -Wno-format          # int != int32_t as far as the compiler is concerned because gcc has int32_t as long int
        -Wno-unused-function # we have some for the docs that aren't called
        -Wno-maybe-uninitialized
)

file(GLOB MQTT_SOURCES "paho.mqtt.embedded-c/MQTTPacket/src/*.c")

# Tell CMake where to find the executable source file
add_executable(${PROJECT_NAME}
        main.cpp
        motor.cpp
        motor.h
        header.h
        ConcreteDoorStates.h
        Door.h
        DoorState.cpp
        DoorState.h
        EEPROM/EEPROM.cpp
        GPIOPin.h
        GPIOPin.cpp
        Button.cpp
        Button.h
        Led.cpp
        Led.h
        Pair.cpp
        Pair.h
        functions.cpp
        functions.h
        encoder.cpp
        encoder.h
        MQTT/Countdown.cpp
        MQTT/Countdown.h
        MQTT/IPStack.cpp
        MQTT/IPStack.h
        MQTT/lwipopts.h
        ${MQTT_SOURCES}
        Door.cpp
        ConcreteDoorStates.cpp
)

# Create map/bin/hex/uf2 files
pico_add_extra_outputs(${PROJECT_NAME})


target_include_directories(${PROJECT_NAME} PRIVATE
        MQTT
        paho.mqtt.embedded-c/MQTTPacket/src
        paho.mqtt.embedded-c/MQTTClient/src
)


# Link to pico_stdlib (gpio, time, etc. functions)
target_link_libraries(${PROJECT_NAME}
        pico_stdlib
        hardware_gpio
        hardware_i2c
        pico_cyw43_arch_lwip_poll
)

# Disable usb output, enable uart output
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 1)