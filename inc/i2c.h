#ifndef I2C_H
#define I2C_H

#include <stdint.h>

typedef struct {
    int fd;
    const char *device;
} i2c_context_t;

int i2c_open(i2c_context_t *ctx, const char *device);
void i2c_close(i2c_context_t *ctx);
int i2c_write(i2c_context_t *ctx, uint8_t addr, const uint8_t *data, uint16_t len);
int i2c_read(i2c_context_t *ctx, uint8_t addr, uint8_t *data, uint16_t len);
int i2c_write_reg(i2c_context_t *ctx, uint8_t addr, uint8_t reg, uint8_t val);
int i2c_read_reg(i2c_context_t *ctx, uint8_t addr, uint8_t reg, uint8_t *val);

#endif
