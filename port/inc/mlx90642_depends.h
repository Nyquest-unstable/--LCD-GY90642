#ifndef MLX90642_DEPENDS_H
#define MLX90642_DEPENDS_H

#include <stdint.h>

int mlx90642_i2c_init(void);
void mlx90642_i2c_deinit(void);
const char* mlx90642_get_i2c_device(void);
void mlx90642_set_i2c_device(const char *device);

int MLX90642_I2CRead(uint8_t slaveAddr, uint16_t startAddress,
                     uint16_t nMemAddressRead, uint16_t *rData);
int MLX90642_Config(uint8_t slaveAddr, uint16_t writeAddress, uint16_t wData);
int MLX90642_I2CCmd(uint8_t slaveAddr, uint16_t i2c_cmd);
int MLX90642_WakeUp(uint8_t slaveAddr);
void MLX90642_Wait_ms(uint16_t time_ms);

#endif