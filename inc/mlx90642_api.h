#ifndef MLX90642_API_H
#define MLX90642_API_H

#include <stdint.h>
#include <stdbool.h>

#define MLX90642_ADDR 0x66
#define MLX90642_PIXEL_COUNT 768
#define MLX90642_SENSOR_W 32
#define MLX90642_SENSOR_H 24

typedef struct {
    float temps[MLX90642_PIXEL_COUNT];
    float ta;
    uint16_t raw_pixels[MLX90642_PIXEL_COUNT];
    uint16_t aux_data[20];
} mlx90642_data_t;

int mlx90642_init(void);
void mlx90642_deinit(void);
int mlx90642_read_temperatures(mlx90642_data_t *data);
int mlx90642_set_refresh_rate(uint8_t rate);
int mlx90642_is_data_ready(void);

#endif