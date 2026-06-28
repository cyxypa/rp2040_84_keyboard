# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(rp2040_84_keyboard C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(rp2040_84_keyboard
    src/main.c
    src/app/app_state.c
    src/keyboard/keyboard.c
    src/keyboard/key_event.c
    src/keyboard/keymap.c
    src/keyboard/matrix.c
    src/led/rgb_led.c
    src/oled/oled.c
    src/oled/oled_anim.c
    src/oled/oled_assets.c
    src/oled/oled_display.c
    src/usb/usb_descriptors.c
    src/usb/usb_hid.c
)

pico_generate_pio_header(rp2040_84_keyboard ${CMAKE_CURRENT_LIST_DIR}/src/led/rt72_led.pio)

target_include_directories(rp2040_84_keyboard PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/src
    ${CMAKE_CURRENT_LIST_DIR}/src/app
    ${CMAKE_CURRENT_LIST_DIR}/src/keyboard
    ${CMAKE_CURRENT_LIST_DIR}/src/led
    ${CMAKE_CURRENT_LIST_DIR}/src/oled
    ${CMAKE_CURRENT_LIST_DIR}/src/usb
)

target_link_libraries(rp2040_84_keyboard PRIVATE
    pico_stdlib
    hardware_pio
    hardware_i2c
    tinyusb_device
    tinyusb_board
)

# This firmware uses USB HID directly; keep stdio off to avoid adding a CDC serial interface.
pico_enable_stdio_usb(rp2040_84_keyboard 0)
pico_enable_stdio_uart(rp2040_84_keyboard 0)

pico_add_extra_outputs(rp2040_84_keyboard)
