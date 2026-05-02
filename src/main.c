#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include "lcd.h"

void draw_demo(lcd_t *lcd) {
    lcd_clear(lcd, COLOR_BLACK);

    lcd_draw_string(lcd, 10, 20, "CoreMP135 LCD Demo", COLOR_WHITE, 2);
    lcd_draw_string(lcd, 10, 60, "Screen: ILI9342C", COLOR_GREEN, 1);
    lcd_draw_string(lcd, 10, 80, "Resolution: 240x320", COLOR_GREEN, 1);
    lcd_draw_string(lcd, 10, 100, "Build: " __DATE__ " " __TIME__, COLOR_CYAN, 1);

    lcd_draw_rect(lcd, 10, 130, 100, 60, COLOR_RED);
    lcd_fill_rect(lcd, 120, 130, 100, 60, COLOR_GREEN);
    lcd_draw_circle(lcd, 180, 220, 30, COLOR_BLUE);

    lcd_draw_line(lcd, 10, 260, 230, 260, COLOR_YELLOW);
    lcd_draw_line(lcd, 10, 270, 230, 290, COLOR_MAGENTA);

    lcd_draw_string(lcd, 10, 300, "Press Ctrl+C to exit", COLOR_WHITE, 1);
}

int main(void) {
    printf("CoreMP135 LCD Demo Application\n");
    printf("Build: %s %s\n", __DATE__, __TIME__);

    lcd_t lcd;
    if (lcd_init(&lcd) != 0) {
        fprintf(stderr, "Failed to initialize LCD\n");
        return 1;
    }

    draw_demo(&lcd);
    printf("Demo displayed on screen. Press Ctrl+C to exit...\n");

    while (1) {
        sleep(1);
    }

    lcd_deinit(&lcd);
    return 0;
}