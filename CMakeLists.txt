cmake_minimum_required(VERSION 3.10)
project(CoreMP135_SysMon VERSION 1.0.0 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra")
set(CMAKE_C_FLAGS_DEBUG "-g -O0")
set(CMAKE_C_FLAGS_RELEASE "-O2")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/out)

include_directories(
    ${CMAKE_SOURCE_DIR}/inc
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/third-part/lvgl
    ${CMAKE_SOURCE_DIR}/third-part/lvgl/src
    ${CMAKE_SOURCE_DIR}/third-part/mlx90642-library-main/inc
)

add_subdirectory(third-part/lvgl)

set(SOURCES
    src/main.c
    src/gpio.c
    src/i2c.c
    src/lcd.c
    src/mlx90642_depends.c
    src/mlx90642_api.c
    src/thermal.c
    src/display.c
    src/log.c
    src/lv_port_disp.c
    src/lv_port_tick.c
    src/sysmon_data.c
    third-part/mlx90642-library-main/src/MLX90642.c
)

set(HEADERS
    inc/gpio.h
    inc/i2c.h
    inc/lcd.h
    inc/thermal.h
    inc/display.h
    inc/mlx90642_api.h
    inc/mlx90642_depends.h
    inc/log.h
    inc/lv_conf.h
    inc/lv_port_disp.h
    inc/lv_port_tick.h
    inc/sysmon_data.h
)

set(CAPTURE_SOURCES
    src/capture.c
    src/gpio.c
    src/i2c.c
    src/mlx90642_depends.c
    src/mlx90642_api.c
    src/log.c
    third-part/mlx90642-library-main/src/MLX90642.c
)

add_executable(CoreMP135_Capture ${CAPTURE_SOURCES} ${HEADERS})
target_link_libraries(CoreMP135_Capture m pthread)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})
target_link_libraries(${PROJECT_NAME} lvgl pthread m)