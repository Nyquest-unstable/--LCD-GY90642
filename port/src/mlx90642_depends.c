#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>
#include "i2c.h"

#define I2C_DEVICE_PATH "/dev/i2c-1"
#define MLX90642_SLAVE_ADDR 0x66

static i2c_context_t g_i2c_ctx;

static int i2c_set_slave(uint8_t addr)
{
    if (ioctl(g_i2c_ctx.fd, I2C_SLAVE, addr) < 0) {
        return -1;
    }
    return 0;
}

int MLX90642_I2CRead(uint8_t slaveAddr, uint16_t startAddress, uint16_t nMemAddressRead, uint16_t *rData)
{
    int ret;
    uint8_t addr_buf[2];
    struct i2c_msg messages[2];
    struct i2c_rdwr_ioctl_data msg_set;

    addr_buf[0] = (startAddress >> 8) & 0xFF;
    addr_buf[1] = startAddress & 0xFF;

    messages[0].addr = slaveAddr;
    messages[0].flags = 0;
    messages[0].len = 2;
    messages[0].buf = addr_buf;

    messages[1].addr = slaveAddr;
    messages[1].flags = I2C_M_RD;
    messages[1].len = nMemAddressRead * 2;
    messages[1].buf = (uint8_t *)rData;

    msg_set.msgs = messages;
    msg_set.nmsgs = 2;

    ret = ioctl(g_i2c_ctx.fd, I2C_RDWR, &msg_set);
    if (ret < 0) {
        return -1;
    }

    for (uint16_t i = 0; i < nMemAddressRead; i++) {
        uint16_t word = rData[i];
        rData[i] = ((word & 0x00FF) << 8) | ((word & 0xFF00) >> 8);
    }

    return 0;
}

int MLX90642_Config(uint8_t slaveAddr, uint16_t writeAddress, uint16_t wData)
{
    uint8_t buf[4];
    int ret;

    buf[0] = (writeAddress >> 8) & 0xFF;
    buf[1] = writeAddress & 0xFF;
    buf[2] = (wData >> 8) & 0xFF;
    buf[3] = wData & 0xFF;

    ret = i2c_set_slave(slaveAddr);
    if (ret < 0) {
        return -1;
    }

    ret = write(g_i2c_ctx.fd, buf, 4);
    if (ret != 4) {
        return -1;
    }

    return 0;
}

int MLX90642_I2CCmd(uint8_t slaveAddr, uint16_t i2c_cmd)
{
    uint8_t buf[2];
    int ret;

    buf[0] = (i2c_cmd >> 8) & 0xFF;
    buf[1] = i2c_cmd & 0xFF;

    ret = i2c_set_slave(slaveAddr);
    if (ret < 0) {
        return -1;
    }

    ret = write(g_i2c_ctx.fd, buf, 2);
    if (ret != 2) {
        return -1;
    }

    return 0;
}

int MLX90642_WakeUp(uint8_t slaveAddr)
{
    return MLX90642_I2CCmd(slaveAddr, 0x0006);
}

void MLX90642_Wait_ms(uint16_t time_ms)
{
    usleep(time_ms * 1000);
}

int mlx90642_i2c_init(void)
{
    return i2c_open(&g_i2c_ctx, I2C_DEVICE_PATH);
}

void mlx90642_i2c_deinit(void)
{
    i2c_close(&g_i2c_ctx);
}

const char* mlx90642_get_i2c_device(void)
{
    return I2C_DEVICE_PATH;
}

void mlx90642_set_i2c_device(const char *device)
{
    if (g_i2c_ctx.fd >= 0) {
        i2c_close(&g_i2c_ctx);
    }
    i2c_open(&g_i2c_ctx, device);
}