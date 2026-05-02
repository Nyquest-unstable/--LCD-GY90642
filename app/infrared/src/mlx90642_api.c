#include "mlx90642_api.h"
#include "mlx90642_depends.h"
#include <MLX90642_depends.h>
#include <MLX90642.h>
#include <stdio.h>
#include <string.h>

#define TA_DIVISOR 100.0f
#define PIXEL_DIVISOR 50.0f

int mlx90642_init(void)
{
    int status;
    uint16_t id[4];

    MLX90642_Wait_ms(50);

    status = MLX90642_I2CRead(MLX90642_ADDR, 0x1230, 4, id);
    if (status < 0) {
        fprintf(stderr, "Failed to read MLX90642 ID\n");
        return -1;
    }

    printf("MLX90642 ID: %04X %04X %04X %04X\n", id[0], id[1], id[2], id[3]);

    status = MLX90642_SetRefreshRate(MLX90642_ADDR, MLX90642_REF_RATE_16HZ);
    if (status < 0) {
        fprintf(stderr, "Failed to set refresh rate\n");
        return -1;
    }

    MLX90642_Wait_ms(20);

    return 0;
}

void mlx90642_deinit(void)
{
}

int mlx90642_is_data_ready(void)
{
    uint16_t flags;
    int status;

    status = MLX90642_I2CRead(MLX90642_ADDR, MLX90642_FLAGS_ADDRESS, 1, &flags);
    if (status < 0) {
        return -1;
    }

    return (flags & 0x0100) ? 1 : 0;
}

int mlx90642_read_temperatures(mlx90642_data_t *data)
{
    int status;
    uint16_t pixel_data[MLX90642_PIXEL_COUNT];
    uint16_t ta_raw;

    status = MLX90642_I2CRead(MLX90642_ADDR, MLX90642_TO_DATA_ADDRESS,
                              MLX90642_PIXEL_COUNT, pixel_data);
    if (status < 0) {
        return -1;
    }

    status = MLX90642_I2CRead(MLX90642_ADDR, MLX90642_TA_DATA_ADDRESS, 1, &ta_raw);
    if (status < 0) {
        return -1;
    }

    data->ta = (float)ta_raw / TA_DIVISOR;

    for (int i = 0; i < MLX90642_PIXEL_COUNT; i++) {
        int16_t signed_val = (int16_t)pixel_data[i];
        data->temps[i] = (float)signed_val / PIXEL_DIVISOR;
        data->raw_pixels[i] = pixel_data[i];
    }

    return 0;
}

int mlx90642_set_refresh_rate(uint8_t rate)
{
    return MLX90642_SetRefreshRate(MLX90642_ADDR, rate);
}