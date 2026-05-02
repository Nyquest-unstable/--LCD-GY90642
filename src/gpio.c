#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "gpio.h"

static char gpio_path[64];

static int write_file(const char *path, const char *value)
{
    FILE *fp = fopen(path, "w");
    if (!fp) return -1;
    fprintf(fp, "%s", value);
    fclose(fp);
    return 0;
}

int gpio_export(uint16_t pin)
{
    snprintf(gpio_path, sizeof(gpio_path), "/sys/class/gpio/export");
    char pin_str[8];
    snprintf(pin_str, sizeof(pin_str), "%d", pin);
    return write_file(gpio_path, pin_str);
}

int gpio_unexport(uint16_t pin)
{
    snprintf(gpio_path, sizeof(gpio_path), "/sys/class/gpio/unexport");
    char pin_str[8];
    snprintf(pin_str, sizeof(pin_str), "%d", pin);
    return write_file(gpio_path, pin_str);
}

int gpio_set_direction(uint16_t pin, const char *direction)
{
    snprintf(gpio_path, sizeof(gpio_path), "/sys/class/gpio/gpio%d/direction", pin);
    return write_file(gpio_path, direction);
}

int gpio_set_value(uint16_t pin, uint8_t value)
{
    snprintf(gpio_path, sizeof(gpio_path), "/sys/class/gpio/gpio%d/value", pin);
    return write_file(gpio_path, value ? "1" : "0");
}

int gpio_get_value(uint16_t pin, uint8_t *value)
{
    snprintf(gpio_path, sizeof(gpio_path), "/sys/class/gpio/gpio%d/value", pin);
    FILE *fp = fopen(gpio_path, "r");
    if (!fp) return -1;
    int c = fgetc(fp);
    fclose(fp);
    *value = (c == '1') ? 1 : 0;
    return 0;
}
