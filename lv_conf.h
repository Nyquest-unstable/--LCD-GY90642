#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

#define LV_HOR_RES_MAX          (240)
#define LV_VER_RES_MAX          (320)

#define LV_COLOR_DEPTH     16

#define LV_USE_SYSMON              1
#define LV_USE_PERF_MONITOR        1
#define LV_USE_MEM_MONITOR         1
#define LV_USE_LABEL               1
#define LV_USE_OBSERVER            1
#define LV_USE_BAR                 1
#define LV_USE_WIN                 1
#define LV_USE_CONT                1

#define LV_SYSMON_REFR_PERIOD_DEF  500

#define LV_USE_PERF_MONITOR_LOG_MODE 0

#define LV_MEM_SIZE    (32U * 1024U)

#define LV_USE_ASSERT_NULL          0
#define LV_USE_ASSERT_MALLOC        0
#define LV_USE_ASSERT_STYLE         0
#define LV_USE_ASSERT_MEM_INTEGRITY 0
#define LV_USE_ASSERT_OBJ           0

#define LV_LOG_LEVEL    LV_LOG_LEVEL_NONE
#define LV_LOG_PRINTF   0

#define LV_COLOR_SCREEN_TRANSP    0

#define LV_DPI                  100

#define LV_TICK_CUSTOM     1
#define LV_TICK_CUSTOM_INCLUDE "lv_port_tick.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (lv_tick_get())

#define LV_DISP_DEF_REFR_PERIOD     30

#define LV_USE_USER_DATA 1

#define LV_USE_ASYNC_READ 0

#endif /*LV_CONF_H*/
