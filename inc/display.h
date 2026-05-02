#ifndef DISPLAY_H
#define DISPLAY_H

#include <stddef.h>
#include <stdint.h>
#include "lcd.h"
#include "thermal.h"

#define DISPLAY_INFO_Y 250
#define DISPLAY_FONT_SIZE 1

typedef struct {
    float refresh_rate;
    float frame_time_ms;
    int frame_count;
    uint32_t last_fps_time;
} display_stats_t;

void display_init_stats(display_stats_t *stats);

void display_update_stats(display_stats_t *stats);

void display_draw_thermal(thermal_data_t *data, uint16_t *lcd_fb);

void display_draw_info(lcd_t *lcd, thermal_data_t *data, display_stats_t *stats);

void display_draw_all(lcd_t *lcd, thermal_data_t *data, display_stats_t *stats);

void display_format_temp(char *buf, size_t len, float temp);

#endif