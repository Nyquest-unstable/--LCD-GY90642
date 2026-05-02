cmake_minimum_required(VERSION 3.10)
project(ThermalCamera VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
set(CMAKE_C_FLAGS_DEBUG "-g -O0")
set(CMAKE_C_FLAGS_RELEASE "-O2")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

include_directories(
    ${CMAKE_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/port/inc
    ${CMAKE_SOURCE_DIR}/port/src
    ${CMAKE_SOURCE_DIR}/app/infrared/inc
    ${CMAKE_SOURCE_DIR}/app/infrared/src
    ${CMAKE_SOURCE_DIR}/app/lvgl/inc
    ${CMAKE_SOURCE_DIR}/app/lvgl/src
    ${CMAKE_SOURCE_DIR}/third-part/lvgl
    ${CMAKE_SOURCE_DIR}/third-part/lvgl/src
    ${CMAKE_SOURCE_DIR}/third-part/mlx90642-library-main/inc
)

add_subdirectory(third-part/lvgl)

set(SOURCES
    src/main.c
    port/src/gpio.c
    port/src/i2c.c
    port/src/lcd.c
    port/src/log.c
    port/src/mlx90642_depends.c
    app/infrared/src/mlx90642_api.c
    app/infrared/src/thermal.c
    app/infrared/src/display.c
    app/lvgl/src/lv_port_disp.c
    app/lvgl/src/lv_port_tick.c
    app/lvgl/src/sysmon_data.c
    third-part/mlx90642-library-main/src/MLX90642.c
)

set(HEADERS
    port/inc/gpio.h
    port/inc/i2c.h
    port/inc/lcd.h
    port/inc/log.h
    port/inc/mlx90642_depends.h
    app/infrared/inc/thermal.h
    app/infrared/inc/display.h
    app/infrared/inc/mlx90642_api.h
    app/lvgl/inc/lv_conf.h
    app/lvgl/inc/lv_port_disp.h
    app/lvgl/inc/lv_port_tick.h
    app/lvgl/inc/sysmon_data.h
)

set(CAPTURE_SOURCES
    port/src/capture.c
    port/src/gpio.c
    port/src/i2c.c
    port/src/log.c
    port/src/mlx90642_depends.c
    app/infrared/src/mlx90642_api.c
    third-part/mlx90642-library-main/src/MLX90642.c
)

add_executable(ThermalCapture ${CAPTURE_SOURCES} ${HEADERS})
target_link_libraries(ThermalCapture m pthread)

add_executable(ThermalCamera ${SOURCES} ${HEADERS})
target_link_libraries(ThermalCamera lvgl pthread m)
