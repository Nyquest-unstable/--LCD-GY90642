#ifndef LOG_H
#define LOG_H

#include <stdio.h>
#include <stdarg.h>

#define LOG_DIR "/log/"
#define LOG_FILE_PREFIX "app_"
#define LOG_FILE_SUFFIX ".log"

#define LOG_MAX_DIR_SIZE (2ULL * 1024 * 1024 * 1024)

typedef enum {
    LOG_LEVEL_DEBUG = 0,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARN,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_NONE
} log_level_t;

typedef struct {
    log_level_t level;
    int file_output;
    int console_output;
    char log_dir[256];
} log_config_t;

int log_init(const char *config_path);

void log_deinit(void);

void log_debug(const char *fmt, ...);

void log_info(const char *fmt, ...);

void log_warn(const char *fmt, ...);

void log_error(const char *fmt, ...);

#endif