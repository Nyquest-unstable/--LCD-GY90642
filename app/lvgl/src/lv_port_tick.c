#include "lv_port_tick.h"
#include <time.h>

void lv_port_tick_init(void) {
    static uint32_t tick = 0;
    (void)tick;
}
