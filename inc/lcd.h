#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LCD_WIDTH  240
#define LCD_HEIGHT 320

#define COLOR_BLACK   0x0000
#define COLOR_WHITE   0xFFFF
#define COLOR_RED     0xF800
#define COLOR_GREEN   0x07E0
#define COLOR_BLUE    0x001F
#define COLOR_YELLOW  0xFFE0
#define COLOR_CYAN    0x07FF
#define COLOR_MAGENTA 0xF81F

typedef struct {
    int fd;
    uint8_t *fb_mem;
    int width;
    int height;
    int bits_per_pixel;
    int line_length;
} lcd_t;

int lcd_init(lcd_t *lcd);
void lcd_deinit(lcd_t *lcd);
void lcd_clear(lcd_t *lcd, uint16_t color);
void lcd_draw_pixel(lcd_t *lcd, int x, int y, uint16_t color);
void lcd_draw_line(lcd_t *lcd, int x1, int y1, int x2, int y2, uint16_t color);
void lcd_draw_rect(lcd_t *lcd, int x, int y, int w, int h, uint16_t color);
void lcd_fill_rect(lcd_t *lcd, int x, int y, int w, int h, uint16_t color);
void lcd_draw_circle(lcd_t *lcd, int cx, int cy, int r, uint16_t color);
void lcd_draw_char(lcd_t *lcd, int x, int y, char c, uint16_t color, uint8_t size);
void lcd_draw_string(lcd_t *lcd, int x, int y, const char *str, uint16_t color, uint8_t size);

#endif