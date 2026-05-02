#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include "log.h"
#include "mlx90642_depends.h"
#include "mlx90642_api.h"

#define CAPTURE_FILE "/root/thermal_frame.raw"

int main(void)
{
    int ret;
    mlx90642_data_t sensor_data;
    FILE *fp;

    log_init("config/log_config.json");
    log_info("CoreMP135 MLX90642 Frame Capture");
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

    log_info("Reading sensor frame...");

    ret = mlx90642_read_temperatures(&sensor_data);
    if (ret < 0) {
        log_error("Failed to read temperatures");
        mlx90642_deinit();
        mlx90642_i2c_deinit();
        log_deinit();
        return 1;
    }

    log_info("Saving raw data to %s", CAPTURE_FILE);

    fp = fopen(CAPTURE_FILE, "wb");
    if (fp == NULL) {
        log_error("Failed to open capture file");
        mlx90642_deinit();
        mlx90642_i2c_deinit();
        log_deinit();
        return 1;
    }

    size_t written = fwrite(sensor_data.temps, sizeof(float), MLX90642_PIXEL_COUNT, fp);
    fclose(fp);

    if (written != MLX90642_PIXEL_COUNT) {
        log_error("Failed to write all pixel data");
        mlx90642_deinit();
        mlx90642_i2c_deinit();
        log_deinit();
        return 1;
    }

    float t_min = sensor_data.temps[0];
    float t_max = sensor_data.temps[0];
    float t_sum = 0;
    for (int i = 0; i < MLX90642_PIXEL_COUNT; i++) {
        if (sensor_data.temps[i] < t_min) t_min = sensor_data.temps[i];
        if (sensor_data.temps[i] > t_max) t_max = sensor_data.temps[i];
        t_sum += sensor_data.temps[i];
    }

    log_info("Capture complete: %d pixels", MLX90642_PIXEL_COUNT);
    log_info("Temperature range: %.2f - %.2f C", t_min, t_max);
    log_info("Average: %.2f C", t_sum / MLX90642_PIXEL_COUNT);

    mlx90642_deinit();
    mlx90642_i2c_deinit();
    log_deinit();

    return 0;
}