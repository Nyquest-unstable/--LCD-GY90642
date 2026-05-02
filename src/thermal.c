#include "thermal.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TEMP_COLOR_LOW  15.0f
#define TEMP_COLOR_HIGH 40.0f

static uint16_t temperature_to_color(float temp, float min, float max)
{
    float range = max - min;
    if (range < 0.001f) {
        range = 0.001f;
    }

    float normalized = (temp - min) / range;
    if (normalized < 0.0f) normalized = 0.0f;
    if (normalized > 1.0f) normalized = 1.0f;

    float t = normalized;
    uint8_t r, g, b;

    if (t < 0.25f) {
        r = 0;
        g = (uint8_t)(255 * (t / 0.25f));
        b = 255;
    } else if (t < 0.5f) {
        r = 0;
        g = 255;
        b = (uint8_t)(255 * (1.0f - (t - 0.25f) / 0.25f));
    } else if (t < 0.75f) {
        r = (uint8_t)(255 * ((t - 0.5f) / 0.25f));
        g = 255;
        b = 0;
    } else {
        r = 255;
        g = (uint8_t)(255 * (1.0f - (t - 0.75f) / 0.25f));
        b = 0;
    }

    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

void thermal_init(thermal_data_t *data)
{
    memset(data, 0, sizeof(thermal_data_t));
    data->t_min = TEMP_COLOR_LOW;
    data->t_max = TEMP_COLOR_HIGH;
}

void thermal_update(thermal_data_t *data, const float *raw_temps)
{
    memcpy(data->temps, raw_temps, sizeof(data->temps));
    thermal_calc_stats(data);
}

void thermal_calc_stats(thermal_data_t *data)
{
    float sum = 0.0f;
    data->t_min = data->temps[0];
    data->t_max = data->temps[0];

    for (int i = 0; i < THERMAL_TOTAL_PIXELS; i++) {
        float t = data->temps[i];
        sum += t;
        if (t < data->t_min) data->t_min = t;
        if (t > data->t_max) data->t_max = t;
    }

    data->t_avg = sum / THERMAL_TOTAL_PIXELS;
}

void thermal_set_auto_range(thermal_data_t *data)
{
    (void)data;
}

void thermal_set_fixed_range(thermal_data_t *data, float min, float max)
{
    data->t_min = min;
    data->t_max = max;
}

uint16_t thermal_temp_to_color(float temp, float min, float max)
{
    return temperature_to_color(temp, min, max);
}

static float bilinear_interpolate(const float *data, float x, float y)
{
    int x0 = (int)x;
    int y0 = (int)y;
    int x1 = x0 + 1;
    int y1 = y0 + 1;

    if (x0 < 0) x0 = 0;
    if (x0 >= THERMAL_SENSOR_WIDTH - 1) x0 = THERMAL_SENSOR_WIDTH - 2;
    if (y0 < 0) y0 = 0;
    if (y0 >= THERMAL_SENSOR_HEIGHT - 1) y0 = THERMAL_SENSOR_HEIGHT - 2;

    if (x1 < 0) x1 = 0;
    if (x1 >= THERMAL_SENSOR_WIDTH) x1 = THERMAL_SENSOR_WIDTH - 1;
    if (y1 < 0) y1 = 0;
    if (y1 >= THERMAL_SENSOR_HEIGHT) y1 = THERMAL_SENSOR_HEIGHT - 1;

    float fx = x - x0;
    float fy = y - y0;

    float v00 = data[y0 * THERMAL_SENSOR_WIDTH + x0];
    float v01 = data[y0 * THERMAL_SENSOR_WIDTH + x1];
    float v10 = data[y1 * THERMAL_SENSOR_WIDTH + x0];
    float v11 = data[y1 * THERMAL_SENSOR_WIDTH + x1];

    float v0 = v00 + fx * (v01 - v00);
    float v1 = v10 + fx * (v11 - v10);
    float v = v0 + fy * (v1 - v0);

    return v;
}

void thermal_render_image(thermal_data_t *data, uint16_t *lcd_fb)
{
    float scale_x = (float)(THERMAL_SENSOR_WIDTH - 1) / THERMAL_DISPLAY_WIDTH;
    float scale_y = (float)(THERMAL_SENSOR_HEIGHT - 1) / THERMAL_DISPLAY_HEIGHT;

    for (int dy = 0; dy < THERMAL_DISPLAY_HEIGHT; dy++) {
        float src_y = dy * scale_y;
        for (int dx = 0; dx < THERMAL_DISPLAY_WIDTH; dx++) {
            float src_x = dx * scale_x;
            float temp = bilinear_interpolate(data->temps, src_x, src_y);
            uint16_t color = temperature_to_color(temp, data->t_min, data->t_max);
            lcd_fb[dy * THERMAL_DISPLAY_WIDTH + dx] = color;
        }
    }
}