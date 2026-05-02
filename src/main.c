#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include "log.h"
#include "lcd.h"
#include "mlx90642_depends.h"
#include "mlx90642_api.h"
#include "thermal.h"
#include "display.h"
#include "lvgl/lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_tick.h"
#include "sysmon_data.h"

static volatile int g_running = 1;

static void signal_handler(int sig)
{
    (void)sig;
    g_running = 0;
}

static int thermal_camera_mode(void)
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

static lv_obj_t *cpu_bar;
static lv_obj_t *cpu_label;
static lv_obj_t *ram_bar;
static lv_obj_t *ram_label;
static lv_obj_t *fps_label;
static sysmon_data_t sys_data;
static pthread_t update_thread;
static volatile sig_atomic_t keep_running = 1;
static const char *screenshot_dir = "/tmp";

static void sig_handler(int sig) {
    (void)sig;
    keep_running = 0;
    g_running = 0;
}

static void *update_sysmon(void *arg) {
    char buf[64];
    (void)arg;

    while(keep_running) {
        sysmon_data_update(&sys_data);

        lv_bar_set_value(cpu_bar, sys_data.cpu_usage, LV_ANIM_ON);
        sprintf(buf, "CPU: %d%%", sys_data.cpu_usage);
        lv_label_set_text(cpu_label, buf);

        lv_bar_set_value(ram_bar, sys_data.mem_usage, LV_ANIM_ON);
        sprintf(buf, "RAM: %d%%", sys_data.mem_usage);
        lv_label_set_text(ram_label, buf);

        sprintf(buf, "FPS: %d", 60);
        lv_label_set_text(fps_label, buf);

        usleep(500000);
    }
    return NULL;
}

void create_sysmon_window(void) {
    lv_obj_t *scr = lv_screen_active();

    lv_obj_t *title = lv_label_create(scr);
    lv_label_set_text(title, "System Monitor");
    lv_obj_set_pos(title, 10, 5);

    fps_label = lv_label_create(scr);
    lv_label_set_text(fps_label, "FPS: 0");
    lv_obj_align(fps_label, LV_ALIGN_TOP_RIGHT, -10, 5);

    lv_obj_t *container = lv_obj_create(scr);
    lv_obj_set_size(container, 280, 180);
    lv_obj_center(container);
    lv_obj_set_layout(container, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(container, 10, 0);

    lv_obj_t *cpu_container = lv_obj_create(container);
    lv_obj_set_size(cpu_container, 120, 160);
    lv_obj_set_layout(cpu_container, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(cpu_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(cpu_container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(cpu_container, 8, 0);

    lv_obj_t *cpu_title = lv_label_create(cpu_container);
    lv_label_set_text(cpu_title, "CPU Usage");
    lv_obj_set_style_text_font(cpu_title, &lv_font_montserrat_14, 0);

    cpu_label = lv_label_create(cpu_container);
    lv_label_set_text(cpu_label, "CPU: 0%");
    lv_obj_set_style_text_font(cpu_label, &lv_font_montserrat_14, 0);

    cpu_bar = lv_bar_create(cpu_container);
    lv_obj_set_size(cpu_bar, 80, 20);
    lv_bar_set_range(cpu_bar, 0, 100);

    lv_obj_t *ram_container = lv_obj_create(container);
    lv_obj_set_size(ram_container, 120, 160);
    lv_obj_set_layout(ram_container, LV_LAYOUT_FLEX);
    lv_obj_set_flex_flow(ram_container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(ram_container, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(ram_container, 8, 0);

    lv_obj_t *ram_title = lv_label_create(ram_container);
    lv_label_set_text(ram_title, "RAM Usage");
    lv_obj_set_style_text_font(ram_title, &lv_font_montserrat_14, 0);

    ram_label = lv_label_create(ram_container);
    lv_label_set_text(ram_label, "RAM: 0%");
    lv_obj_set_style_text_font(ram_label, &lv_font_montserrat_14, 0);

    ram_bar = lv_bar_create(ram_container);
    lv_obj_set_size(ram_bar, 80, 20);
    lv_bar_set_range(ram_bar, 0, 100);
}

static int sysmon_mode(int argc, char *argv[])
{
    int i;
    int screenshot_mode = 0;

    for(i = 1; i < argc; i++) {
        if(strcmp(argv[i], "-p") == 0) {
            screenshot_mode = 1;
        } else if(strcmp(argv[i], "-d") == 0 && i + 1 < argc) {
            screenshot_dir = argv[i + 1];
            i++;
        }
    }

    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);

    lv_init();

    if(lv_port_disp_init() != 0) {
        return 1;
    }

    sysmon_data_init();
    create_sysmon_window();

    lv_port_disp_set_screenshot_dir(screenshot_dir);

    if(screenshot_mode) {
        sleep(1);
        int j;
        for(j = 0; j < 10; j++) {
            lv_timer_handler();
            usleep(50000);
        }
        return lv_port_disp_save_screenshot();
    }

    pthread_create(&update_thread, NULL, update_sysmon, NULL);

    while(keep_running) {
        lv_timer_handler();
        usleep(10000);
    }

    pthread_join(update_thread, NULL);

    return 0;
}

int main(int argc, char *argv[])
{
    if(argc > 1 && strcmp(argv[1], "sysmon") == 0) {
        return sysmon_mode(argc, argv);
    }
    return thermal_camera_mode();
}