#ifndef _IO_EXP_H_
#define _IO_EXP_H_

#include <stdint.h>

void io_exp_init(void);
void io_exp_port_0_set_bits(uint8_t bits);
void io_exp_port_0_clear_bits(uint8_t bits);
void io_exp_port_1_set_bits(uint8_t bits);
void io_exp_port_1_clear_bits(uint8_t bits);
void io_exp_port_0_change_bits(uint8_t mask, uint8_t bits);
void io_exp_port_1_change_bits(uint8_t mask, uint8_t bits);

#endif /* _IO_EXP_H_ */
