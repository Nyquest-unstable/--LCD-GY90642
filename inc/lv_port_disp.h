#ifndef LV_PORT_DISP_H
#define LV_PORT_DISP_H

#include <lvgl/lvgl.h>

int lv_port_disp_init(void);
void lv_port_disp_set_screenshot_dir(const char *dir);
int lv_port_disp_save_screenshot(void);

#endif
