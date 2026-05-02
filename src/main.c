#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <signal.h>
#include "lvgl/lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_tick.h"
#include "sysmon_data.h"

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

int main(int argc, char *argv[]) {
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
