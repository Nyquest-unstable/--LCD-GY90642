#ifndef THERMAL_H
#define THERMAL_H

#include <stdint.h>

#define THERMAL_SENSOR_WIDTH  32
#define THERMAL_SENSOR_HEIGHT 24
#define THERMAL_TOTAL_PIXELS (THERMAL_SENSOR_WIDTH * THERMAL_SENSOR_HEIGHT)

#define THERMAL_DISPLAY_WIDTH  240
#define THERMAL_DISPLAY_HEIGHT 240

#define THERMAL_SCALE_X (THERMAL_DISPLAY_WIDTH / THERMAL_SENSOR_WIDTH)
#define THERMAL_SCALE_Y (THERMAL_DISPLAY_HEIGHT / THERMAL_SENSOR_HEIGHT)

typedef struct {
    float temps[THERMAL_TOTAL_PIXELS];
    float t_min;
    float t_max;
    float t_avg;
    uint16_t colors[THERMAL_TOTAL_PIXELS];
} thermal_data_t;

typedef struct {
    float min;
    float max;
} thermal_range_t;

void thermal_init(thermal_data_t *data);

void thermal_update(thermal_data_t *data, const float *raw_temps);

void thermal_render_image(thermal_data_t *data, uint16_t *lcd_fb);

void thermal_calc_stats(thermal_data_t *data);

void thermal_set_auto_range(thermal_data_t *data);

void thermal_set_fixed_range(thermal_data_t *data, float min, float max);

uint16_t thermal_temp_to_color(float temp, float min, float max);

static inline int thermal_xy_to_index(int x, int y)
{
    return y * THERMAL_SENSOR_WIDTH + x;
}

#endif