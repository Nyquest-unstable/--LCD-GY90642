#include "display.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/time.h>

#define COLOR_INFO_BG    0x0000
#define COLOR_INFO_TEXT  0xFFFF
#define COLOR_MAX_TEXT   0xF800
#define COLOR_MIN_TEXT   0x001F
#define COLOR_AVG_TEXT   0x07E0
#define COLOR_RATE_TEXT  0x07FF

void display_init_stats(display_stats_t *stats)
{
    memset(stats, 0, sizeof(display_stats_t));
    stats->last_fps_time = 0;
}

void display_update_stats(display_stats_t *stats)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    uint32_t current_time = tv.tv_sec * 1000 + tv.tv_usec / 1000;

    if (stats->last_fps_time == 0) {
        stats->last_fps_time = current_time;
        return;
    }

    stats->frame_count++;

    if (current_time - stats->last_fps_time >= 1000) {
        stats->refresh_rate = (float)stats->frame_count * 1000.0f /
                             (float)(current_time - stats->last_fps_time);
        stats->frame_time_ms = (float)(current_time - stats->last_fps_time) /
                              (float)stats->frame_count;
        stats->frame_count = 0;
        stats->last_fps_time = current_time;
    }
}

void display_format_temp(char *buf, size_t len, float temp)
{
    snprintf(buf, len, "%.1fC", temp);
}

void display_draw_thermal(thermal_data_t *data, uint16_t *lcd_fb)
{
    thermal_render_image(data, lcd_fb);
}

void display_draw_info(lcd_t *lcd, thermal_data_t *data, display_stats_t *stats)
{
    char temp_str[32];

    lcd_fill_rect(lcd, 0, DISPLAY_INFO_Y, LCD_WIDTH, LCD_HEIGHT - DISPLAY_INFO_Y, COLOR_INFO_BG);

    lcd_draw_line(lcd, 0, DISPLAY_INFO_Y, LCD_WIDTH - 1, DISPLAY_INFO_Y, COLOR_INFO_TEXT);

    display_format_temp(temp_str, sizeof(temp_str), data->t_max);
    lcd_draw_string(lcd, 10, DISPLAY_INFO_Y + 10, "MAX:", COLOR_MAX_TEXT, DISPLAY_FONT_SIZE);
    lcd_draw_string(lcd, 50, DISPLAY_INFO_Y + 10, temp_str, COLOR_MAX_TEXT, DISPLAY_FONT_SIZE);

    display_format_temp(temp_str, sizeof(temp_str), data->t_min);
    lcd_draw_string(lcd, 110, DISPLAY_INFO_Y + 10, "MIN:", COLOR_MIN_TEXT, DISPLAY_FONT_SIZE);
    lcd_draw_string(lcd, 150, DISPLAY_INFO_Y + 10, temp_str, COLOR_MIN_TEXT, DISPLAY_FONT_SIZE);

    display_format_temp(temp_str, sizeof(temp_str), data->t_avg);
    lcd_draw_string(lcd, 10, DISPLAY_INFO_Y + 30, "AVG:", COLOR_AVG_TEXT, DISPLAY_FONT_SIZE);
    lcd_draw_string(lcd, 50, DISPLAY_INFO_Y + 30, temp_str, COLOR_AVG_TEXT, DISPLAY_FONT_SIZE);

    if (stats->refresh_rate > 0) {
        snprintf(temp_str, sizeof(temp_str), "%.1f Hz", stats->refresh_rate);
        lcd_draw_string(lcd, 110, DISPLAY_INFO_Y + 30, temp_str, COLOR_RATE_TEXT, DISPLAY_FONT_SIZE);
    }
}

void display_draw_all(lcd_t *lcd, thermal_data_t *data, display_stats_t *stats)
{
    static uint16_t fb[THERMAL_DISPLAY_WIDTH * THERMAL_DISPLAY_HEIGHT];

    display_draw_thermal(data, fb);

    for (int y = 0; y < THERMAL_DISPLAY_HEIGHT; y++) {
        for (int x = 0; x < THERMAL_DISPLAY_WIDTH; x++) {
            lcd_draw_pixel(lcd, x, y, fb[y * THERMAL_DISPLAY_WIDTH + x]);
        }
    }

    display_draw_info(lcd, data, stats);
}