#include "sysmon_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long prev_user, prev_nice, prev_system, prev_idle;

void sysmon_data_init(void) {
    prev_user = prev_nice = prev_system = prev_idle = 0;
}

static int read_cpu_usage(void) {
    FILE *fp = fopen("/proc/stat", "r");
    if(fp == NULL) return 0;
    
    unsigned long user, nice, system, idle, iowait, irq, softirq;
    fscanf(fp, "cpu %lu %lu %lu %lu %lu %lu %lu", &user, &nice, &system, &idle, &iowait, &irq, &softirq);
    fclose(fp);
    
    if(prev_user == 0) {
        prev_user = user;
        prev_nice = nice;
        prev_system = system;
        prev_idle = idle;
        return 0;
    }
    
    unsigned long delta_user = user - prev_user;
    unsigned long delta_nice = nice - prev_nice;
    unsigned long delta_system = system - prev_system;
    unsigned long delta_idle = idle - prev_idle;
    
    unsigned long total = delta_user + delta_nice + delta_system + delta_idle;
    unsigned long used = delta_user + delta_nice + delta_system;
    
    prev_user = user;
    prev_nice = nice;
    prev_system = system;
    prev_idle = idle;
    
    if(total == 0) return 0;
    return (int)(used * 100 / total);
}

static void read_mem_usage(sysmon_data_t *data) {
    FILE *fp = fopen("/proc/meminfo", "r");
    if(fp == NULL) return;
    
    char line[128];
    while(fgets(line, sizeof(line), fp)) {
        if(strncmp(line, "MemTotal:", 9) == 0) {
            sscanf(line, "MemTotal: %lu kB", &data->mem_total);
        } else if(strncmp(line, "MemFree:", 8) == 0) {
            sscanf(line, "MemFree: %lu kB", &data->mem_free);
        } else if(strncmp(line, "Buffers:", 8) == 0) {
            unsigned long buff;
            sscanf(line, "Buffers: %lu kB", &buff);
            data->mem_free += buff;
        } else if(strncmp(line, "Cached:", 7) == 0) {
            unsigned long cached;
            sscanf(line, "Cached: %lu kB", &cached);
            data->mem_free += cached;
        }
    }
    fclose(fp);
    
    data->mem_used = data->mem_total - data->mem_free;
    if(data->mem_total > 0) {
        data->mem_usage = (int)(data->mem_used * 100 / data->mem_total);
    } else {
        data->mem_usage = 0;
    }
}

void sysmon_data_update(sysmon_data_t *data) {
    data->cpu_usage = read_cpu_usage();
    read_mem_usage(data);
}
