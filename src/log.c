#include "log.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <errno.h>
#include <pthread.h>
#include <limits.h>

static log_config_t g_config = {
    .level = LOG_LEVEL_DEBUG,
    .file_output = 1,
    .console_output = 1
};
static FILE *g_log_file = NULL;
static pthread_mutex_t g_log_mutex = PTHREAD_MUTEX_INITIALIZER;
static char g_current_date[10] = {0};

static const char *log_level_names[] = {
    "DEBUG",
    "INFO",
    "WARN",
    "ERROR",
    "NONE"
};

static log_level_t log_level_from_string(const char *str)
{
    if (!str)
        return LOG_LEVEL_DEBUG;
    
    for (int i = 0; i < LOG_LEVEL_NONE; i++) {
        if (strcasecmp(str, log_level_names[i]) == 0) {
            return (log_level_t)i;
        }
    }
    return LOG_LEVEL_DEBUG;
}

static char *json_find_value(char *json, const char *key)
{
    char *key_start, *value_start, *value_end;
    char key_pattern[256];
    
    snprintf(key_pattern, sizeof(key_pattern), "\"%s\"", key);
    key_start = strstr(json, key_pattern);
    if (!key_start)
        return NULL;
    
    value_start = strchr(key_start + strlen(key_pattern), ':');
    if (!value_start)
        return NULL;
    value_start++;
    
    while (*value_start == ' ' || *value_start == '\t' || *value_start == '\n')
        value_start++;
    
    if (*value_start == '\"') {
        value_start++;
        value_end = strchr(value_start, '\"');
    } else {
        value_end = value_start;
        while (*value_end != ',' && *value_end != '}' && *value_end != '\0')
            value_end++;
    }
    
    if (!value_end)
        return NULL;
    
    *value_end = '\0';
    return strdup(value_start);
}

static int log_load_config(const char *config_path)
{
    FILE *fp = fopen(config_path, "r");
    if (!fp) {
        fprintf(stderr, "Log config file not found: %s, using defaults\n", config_path);
        return -1;
    }
    
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    
    char *json = malloc(size + 1);
    if (!json) {
        fclose(fp);
        return -1;
    }
    
    fread(json, 1, size, fp);
    json[size] = '\0';
    fclose(fp);
    
    char *value;
    
    value = json_find_value(json, "log_level");
    if (value) {
        g_config.level = log_level_from_string(value);
        free(value);
    }
    
    value = json_find_value(json, "log_dir");
    if (value) {
        strncpy(g_config.log_dir, value, sizeof(g_config.log_dir) - 1);
        free(value);
    } else {
        strcpy(g_config.log_dir, LOG_DIR);
    }
    
    value = json_find_value(json, "file_output");
    if (value) {
        g_config.file_output = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
        free(value);
    }
    
    value = json_find_value(json, "console_output");
    if (value) {
        g_config.console_output = (strcmp(value, "true") == 0 || strcmp(value, "1") == 0);
        free(value);
    }
    
    free(json);
    return 0;
}

static uint64_t log_get_dir_size(const char *dir_path)
{
    DIR *dir = opendir(dir_path);
    if (!dir)
        return 0;
    
    uint64_t total_size = 0;
    struct dirent *entry;
    
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.')
            continue;
        
        char file_path[PATH_MAX];
        snprintf(file_path, sizeof(file_path), "%s/%s", dir_path, entry->d_name);
        
        struct stat st;
        if (stat(file_path, &st) == 0 && S_ISREG(st.st_mode)) {
            total_size += st.st_size;
        }
    }
    
    closedir(dir);
    return total_size;
}

static void log_clean_old_files(const char *dir_path)
{
    DIR *dir = opendir(dir_path);
    if (!dir)
        return;
    
    struct dirent *entries[256];
    struct stat stats[256];
    int count = 0;
    
    while ((entries[count] = readdir(dir)) != NULL && count < 256) {
        if (entries[count]->d_name[0] == '.')
            continue;
        
        char file_path[PATH_MAX];
        snprintf(file_path, sizeof(file_path), "%s/%s", dir_path, entries[count]->d_name);
        
        if (stat(file_path, &stats[count]) != 0 || !S_ISREG(stats[count].st_mode)) {
            entries[count] = NULL;
            continue;
        }
        count++;
    }
    closedir(dir);
    
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (stats[i].st_mtime > stats[j].st_mtime) {
                struct dirent *tmp_ent = entries[i];
                struct stat tmp_stat = stats[i];
                entries[i] = entries[j];
                stats[i] = stats[j];
                entries[j] = tmp_ent;
                stats[j] = tmp_stat;
            }
        }
    }
    
    uint64_t current_size = log_get_dir_size(dir_path);
    for (int i = 0; i < count && current_size > LOG_MAX_DIR_SIZE; i++) {
        if (!entries[i])
            continue;
        
        char file_path[PATH_MAX];
        snprintf(file_path, sizeof(file_path), "%s/%s", dir_path, entries[i]->d_name);
        
        if (remove(file_path) == 0) {
            current_size -= stats[i].st_size;
        }
    }
}

static int log_open_file(void)
{
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char date_str[10];
    
    strftime(date_str, sizeof(date_str), "%Y%m%d", tm);
    
    if (strcmp(date_str, g_current_date) == 0 && g_log_file)
        return 0;
    
    if (g_log_file) {
        fclose(g_log_file);
        g_log_file = NULL;
    }
    
    mkdir(g_config.log_dir, 0755);
    
    char file_path[PATH_MAX];
    snprintf(file_path, sizeof(file_path), "%s%s%s%s", 
             g_config.log_dir, LOG_FILE_PREFIX, date_str, LOG_FILE_SUFFIX);
    
    g_log_file = fopen(file_path, "a");
    if (!g_log_file) {
        fprintf(stderr, "Failed to open log file: %s\n", file_path);
        return -1;
    }
    
    strcpy(g_current_date, date_str);
    
    log_clean_old_files(g_config.log_dir);
    
    return 0;
}

void log_write(log_level_t level, const char *fmt, va_list args)
{
    if (level < g_config.level)
        return;
    
    pthread_mutex_lock(&g_log_mutex);
    
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char time_str[32];
    
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm);
    
    if (g_config.console_output) {
        fprintf(stderr, "[%s] [%s] ", time_str, log_level_names[level]);
        vfprintf(stderr, fmt, args);
        fprintf(stderr, "\n");
    }
    
    if (g_config.file_output) {
        if (log_open_file() == 0 && g_log_file) {
            fprintf(g_log_file, "[%s] [%s] ", time_str, log_level_names[level]);
            vfprintf(g_log_file, fmt, args);
            fprintf(g_log_file, "\n");
            fflush(g_log_file);
        }
    }
    
    pthread_mutex_unlock(&g_log_mutex);
}

int log_init(const char *config_path)
{
    strcpy(g_config.log_dir, LOG_DIR);
    
    if (config_path) {
        log_load_config(config_path);
    }
    
    mkdir(g_config.log_dir, 0755);
    
    return 0;
}

void log_deinit(void)
{
    pthread_mutex_lock(&g_log_mutex);
    if (g_log_file) {
        fclose(g_log_file);
        g_log_file = NULL;
    }
    pthread_mutex_unlock(&g_log_mutex);
    pthread_mutex_destroy(&g_log_mutex);
}

void log_debug(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_write(LOG_LEVEL_DEBUG, fmt, args);
    va_end(args);
}

void log_info(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_write(LOG_LEVEL_INFO, fmt, args);
    va_end(args);
}

void log_warn(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_write(LOG_LEVEL_WARN, fmt, args);
    va_end(args);
}

void log_error(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    log_write(LOG_LEVEL_ERROR, fmt, args);
    va_end(args);
}