#include "lv_port_disp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <linux/fb.h>
#include <time.h>
#include <sys/stat.h>
#include <stdbool.h>

static lv_display_t *disp;
static uint16_t *fb_buf;
static int fb_fd = -1;
static struct fb_var_screeninfo vinfo;
static struct fb_fix_screeninfo finfo;
static int screen_size;
static int fb_width;
static int fb_height;
static int fb_stride;
static char screenshot_dir[256] = "/tmp";
static volatile bool flush_enabled = true;

static void disp_flush(lv_display_t *disp_drv, const lv_area_t *area, uint8_t *px_map) {
    if(flush_enabled == false) {
        lv_display_flush_ready(disp_drv);
        return;
    }
    
    if(fb_buf == NULL || disp_drv == NULL || area == NULL || px_map == NULL) {
        if(disp_drv) lv_display_flush_ready(disp_drv);
        return;
    }

    int32_t x, y;
    uint8_t *src = px_map;
    int32_t stride = lv_display_get_horizontal_resolution(disp_drv);

    for(y = area->y1; y <= area->y2; y++) {
        for(x = area->x1; x <= area->x2; x++) {
            if(y < fb_height && x < fb_width && y >= 0 && x >= 0) {
                uint16_t pixel = *(uint16_t *)(src + ((y - area->y1) * stride + (x - area->x1)) * 2);
                uint16_t swapped = ((pixel >> 11) & 0x001F) | (pixel & 0x07E0) | ((pixel << 11) & 0xF800);
                fb_buf[y * fb_stride / 2 + x] = swapped;
            }
        }
    }

    if(fb_fd >= 0) {
        fsync(fb_fd);
    }

    lv_display_flush_ready(disp_drv);
}

int lv_port_disp_init(void) {
    fb_fd = open("/dev/fb1", O_RDWR);
    if(fb_fd < 0) {
        perror("Failed to open /dev/fb0");
        return -1;
    }

    if(ioctl(fb_fd, FBIOGET_VSCREENINFO, &vinfo) < 0) {
        close(fb_fd);
        return -1;
    }

    if(ioctl(fb_fd, FBIOGET_FSCREENINFO, &finfo) < 0) {
        close(fb_fd);
        return -1;
    }

    fb_width = vinfo.xres;
    fb_height = vinfo.yres;
    fb_stride = finfo.line_length;
    screen_size = finfo.smem_len;

    fb_buf = mmap(NULL, screen_size, PROT_READ | PROT_WRITE, MAP_SHARED, fb_fd, 0);
    if(fb_buf == MAP_FAILED || fb_buf == NULL) {
        close(fb_fd);
        fb_buf = NULL;
        return -1;
    }

    memset(fb_buf, 0, screen_size);

    disp = lv_display_create(fb_width, fb_height);
    if(disp == NULL) {
        return -1;
    }

    lv_display_set_flush_cb(disp, disp_flush);
    lv_display_set_color_format(disp, LV_COLOR_FORMAT_RGB565);

    LV_ATTRIBUTE_MEM_ALIGN
    static uint8_t buf[1280 * 720 * 2];
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_DIRECT);

    return 0;
}

void lv_port_disp_set_screenshot_dir(const char *dir) {
    if(dir) {
        strncpy(screenshot_dir, dir, sizeof(screenshot_dir) - 1);
        screenshot_dir[sizeof(screenshot_dir) - 1] = '\0';
    }
}

int lv_port_disp_save_screenshot(void) {
    if(fb_buf == NULL) {
        return -1;
    }

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char filename[512];
    char logfile[512];
    
    snprintf(filename, sizeof(filename), "%s/screen_%04d%02d%02d_%02d%02d%02d.raw",
             screenshot_dir,
             tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday,
             tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec);
    
    snprintf(logfile, sizeof(logfile), "%s/screenshot.log", screenshot_dir);

    FILE *fp = fopen(filename, "wb");
    if(fp == NULL) {
        return -1;
    }

    size_t pixel_count = fb_width * fb_height;
    size_t written = fwrite(fb_buf, sizeof(uint16_t), pixel_count, fp);
    fclose(fp);

    if(written != pixel_count) {
        return -1;
    }

    FILE *log = fopen(logfile, "a");
    if(log) {
        fprintf(log, "[%04d-%02d-%02d %02d:%02d:%02d] Screenshot: %s (%dx%d, %zu bytes)\n",
                tm_info->tm_year + 1900, tm_info->tm_mon + 1, tm_info->tm_mday,
                tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec,
                filename, fb_width, fb_height, pixel_count * sizeof(uint16_t));
        fclose(log);
    }

    printf("Screenshot saved: %s\n", filename);
    return 0;
}
