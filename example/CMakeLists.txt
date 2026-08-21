add_executable(${NAME}
    ${NAME}.c
)

target_link_libraries(${NAME}
    pico_stdlib
    hardware_i2c
    pico_dfrobot_rgblcd1602
)

target_include_directories(${NAME} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

pico_enable_stdio_usb(${NAME} 1)
pico_enable_stdio_uart(${NAME} 0)

pico_add_extra_outputs(${NAME})
