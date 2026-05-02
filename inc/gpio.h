#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

int gpio_export(uint16_t pin);
int gpio_unexport(uint16_t pin);
int gpio_set_direction(uint16_t pin, const char *direction);
int gpio_set_value(uint16_t pin, uint8_t value);
int gpio_get_value(uint16_t pin, uint8_t *value);

#endif
