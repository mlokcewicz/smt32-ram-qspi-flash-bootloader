# drivers target
add_library(drivers STATIC)

target_include_directories(drivers PUBLIC .)

target_sources(drivers PRIVATE dummy.c)

target_link_libraries(drivers cmsis_5 cmsis_device_l4)