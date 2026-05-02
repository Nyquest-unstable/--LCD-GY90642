#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include "log.h"
#include "lcd.h"
#include "mlx90642_depends.h"
#include "mlx90642_api.h"
#include "thermal.h"
#include "display.h"

static volatile int g_running = 1;

static void signal_handler(int sig)
{
    (void)sig;
    g_running = 0;
}

int main(void)
{
    int ret;
    lcd_t lcd;
    mlx90642_data_t sensor_data;
    thermal_data_t thermal;
    display_stats_t stats;
    struct timespec ts_start, ts_end;
    long elapsed_ms;

    log_init("config/log_config.json");
    log_info("CoreMP135 MLX90642 Thermal Camera Application");
    log_info("Build: %s %s", __DATE__, __TIME__);

    ret = mlx90642_i2c_init();
    if (ret < 0) {
        log_error("Failed to initialize I2C");
        log_deinit();
        return 1;
    }

    ret = mlx90642_init();
    if (ret < 0) {
        log_error("Failed to initialize MLX90642 sensor");
        mlx90642_i2c_deinit();
        log_deinit();
        return 1;
    }

    ret = lcd_init(&lcd);
    if (ret != 0) {
        log_error("Failed to initialize LCD");
        mlx90642_deinit();
        mlx90642_i2c_deinit();
        log_deinit();
        return 1;
    }

    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);

    thermal_init(&thermal);
    display_init_stats(&stats);

    lcd_clear(&lcd, COLOR_BLACK);

    log_info("Thermal camera started. Press Ctrl+C to exit.");

    while (g_running) {
        clock_gettime(CLOCK_MONOTONIC, &ts_start);

        ret = mlx90642_read_temperatures(&sensor_data);
        if (ret == 0) {
            thermal_update(&thermal, sensor_data.temps);
            display_draw_all(&lcd, &thermal, &stats);
        }

        clock_gettime(CLOCK_MONOTONIC, &ts_end);
        elapsed_ms = (ts_end.tv_sec - ts_start.tv_sec) * 1000 +
                     (ts_end.tv_nsec - ts_start.tv_nsec) / 1000000;

        display_update_stats(&stats);

        if (elapsed_ms < 50) {
            usleep((50 - elapsed_ms) * 1000);
        }
    }

    log_info("Shutting down...");

    lcd_clear(&lcd, COLOR_BLACK);
    lcd_draw_string(&lcd, 10, 150, "Thermal Camera Closed", COLOR_WHITE, 2);
    sleep(1);

    lcd_deinit(&lcd);
    mlx90642_deinit();
    mlx90642_i2c_deinit();

    log_info("Done.");
    log_deinit();
    return 0;
}