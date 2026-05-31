#include "main.h"
#include "io_exp.h"

extern I2C_HandleTypeDef hi2c1;

/**
 * @brief Set all IO expander pins to output mode
 */
void io_exp_init(void) {
    uint8_t output_config[3] = {IO_EXP_PORT_0_CONF_ADDR, 0x00, 0x00};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, output_config, sizeof(output_config), HAL_MAX_DELAY);
}

/**
 * @brief Sets bits in the IO expander port 0
 *
 * @param bits Mask to set
 */
void io_exp_port_0_set_bits(uint8_t bits) {
    uint8_t io_exp_port_0;
    uint8_t PORT_0_ADDR = IO_EXP_PORT_0_ADDR;
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, &PORT_0_ADDR, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, IO_EXP_I2C_ADDR<<1, &io_exp_port_0, 1, HAL_MAX_DELAY);
    io_exp_port_0 |= bits; // Set bits high
    uint8_t cmd[2] = {PORT_0_ADDR, io_exp_port_0};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, cmd, sizeof(cmd), HAL_MAX_DELAY);
  }
  
  /**
   * @brief Clears bits in the IO expander port 0
   *
   * @param bits Mask to clear
   */
  void io_exp_port_0_clear_bits(uint8_t bits) {
    uint8_t io_exp_port_0;
    uint8_t PORT_0_ADDR = IO_EXP_PORT_0_ADDR;
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, &PORT_0_ADDR, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, IO_EXP_I2C_ADDR<<1, &io_exp_port_0, 1, HAL_MAX_DELAY);
    io_exp_port_0 &= ~bits; // Set bits low
    uint8_t cmd[2] = {PORT_0_ADDR, io_exp_port_0};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, cmd, sizeof(cmd), HAL_MAX_DELAY);
  }

/**
 * @brief Sets bits in the IO expander port 1
 *
 * @param bits Mask to set
 */
void io_exp_port_1_set_bits(uint8_t bits) {
    uint8_t io_exp_port_1;
    uint8_t PORT_1_ADDR = IO_EXP_PORT_1_ADDR;
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, &PORT_1_ADDR, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, IO_EXP_I2C_ADDR<<1, &io_exp_port_1, 1, HAL_MAX_DELAY);
    io_exp_port_1 |= bits; // Set bits high
    uint8_t cmd[2] = {PORT_1_ADDR, io_exp_port_1};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, cmd, sizeof(cmd), HAL_MAX_DELAY);
}
  
/**
 * @brief Clears bits in the IO expander port 1
 *
 * @param bits Mask to clear
 */
void io_exp_port_1_clear_bits(uint8_t bits) {
    uint8_t io_exp_port_1;
    uint8_t PORT_1_ADDR = IO_EXP_PORT_1_ADDR;
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, &PORT_1_ADDR, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, IO_EXP_I2C_ADDR<<1, &io_exp_port_1, 1, HAL_MAX_DELAY);
    io_exp_port_1 &= ~bits; // Set bits low
    uint8_t cmd[2] = {PORT_1_ADDR, io_exp_port_1};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, cmd, sizeof(cmd), HAL_MAX_DELAY);
}

/**
 * @brief Changes bits in the IO expander port 0
 *
 * @param mask Mask to clear
 * @param bits Mask to set
 */
void io_exp_port_0_change_bits(uint8_t mask, uint8_t bits) {
    uint8_t io_exp_port_0;
    uint8_t PORT_0_ADDR = IO_EXP_PORT_0_ADDR;
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, &PORT_0_ADDR, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, IO_EXP_I2C_ADDR<<1, &io_exp_port_0, 1, HAL_MAX_DELAY);
    io_exp_port_0 = (io_exp_port_0 & ~mask) | bits;
    uint8_t cmd[2] = {PORT_0_ADDR, io_exp_port_0};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, cmd, sizeof(cmd), HAL_MAX_DELAY);
}

/**
 * @brief Changes bits in the IO expander port 1
 *
 * @param mask Mask to clear
 * @param bits Mask to set
 */
void io_exp_port_1_change_bits(uint8_t mask, uint8_t bits) {
    uint8_t io_exp_port_1;
    uint8_t PORT_1_ADDR = IO_EXP_PORT_1_ADDR;
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, &PORT_1_ADDR, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, IO_EXP_I2C_ADDR<<1, &io_exp_port_1, 1, HAL_MAX_DELAY);
    io_exp_port_1 = (io_exp_port_1 & ~mask) | bits;
    uint8_t cmd[2] = {PORT_1_ADDR, io_exp_port_1};
    HAL_I2C_Master_Transmit(&hi2c1, IO_EXP_I2C_ADDR<<1, cmd, sizeof(cmd), HAL_MAX_DELAY);
}
