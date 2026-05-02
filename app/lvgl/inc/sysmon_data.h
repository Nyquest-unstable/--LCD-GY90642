#ifndef SYSMON_DATA_H
#define SYSMON_DATA_H

typedef struct {
    int cpu_usage;
    int mem_usage;
    unsigned long mem_total;
    unsigned long mem_used;
    unsigned long mem_free;
} sysmon_data_t;

void sysmon_data_init(void);
void sysmon_data_update(sysmon_data_t *data);

#endif /* SYSMON_DATA_H */
