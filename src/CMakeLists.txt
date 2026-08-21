add_library(pico_dfrobot_rgblcd1602 INTERFACE)

target_sources(pico_dfrobot_rgblcd1602
  INTERFACE
  ${CMAKE_CURRENT_LIST_DIR}/pico_dfrobot_rgblcd1602.c
  ${CMAKE_CURRENT_LIST_DIR}/include/rgblcd1602.h
)

target_include_directories(pico_dfrobot_rgblcd1602
  INTERFACE
  ${CMAKE_CURRENT_LIST_DIR}/include
)

target_link_libraries(pico_dfrobot_rgblcd1602
  INTERFACE
  hardware_i2c
)
