#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include "i2c.h"

int i2c_open(i2c_context_t *ctx, const char *device)
{
    ctx->fd = open(device, O_RDWR);
    if (ctx->fd < 0) {
        return -1;
    }
    ctx->device = device;
    return 0;
}

void i2c_close(i2c_context_t *ctx)
{
    if (ctx->fd >= 0) {
        close(ctx->fd);
        ctx->fd = -1;
    }
}

int i2c_write(i2c_context_t *ctx, uint8_t addr, const uint8_t *data, uint16_t len)
{
    if (ioctl(ctx->fd, I2C_SLAVE, addr) < 0) return -1;
    return write(ctx->fd, data, len) == len ? 0 : -1;
}

int i2c_read(i2c_context_t *ctx, uint8_t addr, uint8_t *data, uint16_t len)
{
    if (ioctl(ctx->fd, I2C_SLAVE, addr) < 0) return -1;
    return read(ctx->fd, data, len) == len ? 0 : -1;
}

int i2c_write_reg(i2c_context_t *ctx, uint8_t addr, uint8_t reg, uint8_t val)
{
    uint8_t buf[2] = {reg, val};
    return i2c_write(ctx, addr, buf, 2);
}

int i2c_read_reg(i2c_context_t *ctx, uint8_t addr, uint8_t reg, uint8_t *val)
{
    if (i2c_write(ctx, addr, &reg, 1) != 0) return -1;
    return i2c_read(ctx, addr, val, 1);
}
