#include <stdint.h>
#include <caps.h>
#include "main.h"
#include "io_exp.h"


#ifndef NOT_ENOUGH_IO
#define NOT_ENOUGH_IO 0
#endif

extern I2C_HandleTypeDef hi2c1;



const uint8_t EXPAND_BYPASS_LUT[12][2] = {
// OUT_BYPASS_B5 downto OUT_BYPASS_B1 (0bxxxxx)
//  Input     Output        Activated banks bankState
    {0b11111, 0b11111}, //  None            0 Never looked up
    {0b11111, 0b11111}, //  1               1
    {0b11111, 0b11111}, //  1               2
    {0b00010, 0b00001}, //  1, 2            3
    {0b00010, 0b00001}, //  1, 2            4
    {0b00100, 0b00010}, //  1, 2, 3         5
    {0b00100, 0b00010}, //  1, 2, 3         6
    {0b01000, 0b00100}, //  1, 2, 3, 4      7
    {0b01000, 0b00100}, //  1, 2, 3, 4      8
    {0b10000, 0b01000}, //  1, 2, 3, 4, 5   9
    {0b10000, 0b01000}, //  1, 2, 3, 4, 5   10
    {0b00000, 0b00000}  //  Deactivate Bypasses (manually)
};

const uint8_t CONTRACT_BYPASS_LUT[12][2] = {
// IN_BYPASS_B5 downto IN_BYPASS_B1 (0bxxxxx)
//  Input     Output        Activated banks bankState
    {0b11111, 0b11111}, //  None            0
    {0b11111, 0b11111}, //  1               1
    {0b11111, 0b11111}, //  1               2
    {0b00001, 0b00010}, //  1, 2            3
    {0b00001, 0b00010}, //  1, 2            4
    {0b00011, 0b00100}, //  1, 2, 3         5
    {0b00011, 0b00100}, //  1, 2, 3         6
    {0b00111, 0b01000}, //  1, 2, 3, 4      7
    {0b00111, 0b01000}, //  1, 2, 3, 4      8
    {0b01111, 0b10000}, //  1, 2, 3, 4, 5   9
    {0b11111, 0b11111}, //  1, 2, 3, 4, 5   10 Never looked up
    {0b00000, 0b00000}  //  Deactivate Bypasses (manually)
};

const uint8_t BYPASS_LUT_SAFE[11][2] = {
// OUT_BYPASS_B5 downto OUT_BYPASS_B1 (0bxxxxx)
//  Input     Output        Activated banks bankState
    {0b11111, 0b11111}, //  None            0 Never looked up
    {0b11111, 0b11111}, //  1               1
    {0b11111, 0b11111}, //  1               2
    {0b00000, 0b00000}, //  1, 2            3
    {0b00000, 0b00000}, //  1, 2            4
    {0b00000, 0b00000}, //  1, 2, 3         5
    {0b00000, 0b00000}, //  1, 2, 3         6
    {0b00000, 0b00000}, //  1, 2, 3, 4      7
    {0b00000, 0b00000}, //  1, 2, 3, 4      8
    {0b00000, 0b00000}, //  1, 2, 3, 4, 5   9
    {0b00000, 0b00000}  //  1, 2, 3, 4, 5   10
};

const uint8_t BYPASS_LUT[11][2] = {
   // OUT_BYPASS_B5 downto OUT_BYPASS_B1 (0bxxxxx)
   //  Input     Output        Activated banks bankState
       {0b11111, 0b11111}, //  None            0
       {0b11111, 0b11111}, //  1               1
       {0b11111, 0b11111}, //  1               2
       {0b01111, 0b01111}, //  1, 2            3
       {0b01111, 0b01111}, //  1, 2            4
       {0b00111, 0b00111}, //  1, 2, 3         5
       {0b00111, 0b00111}, //  1, 2, 3         6
       {0b00011, 0b00011}, //  1, 2, 3, 4      7
       {0b00011, 0b00011}, //  1, 2, 3, 4      8
       {0b00001, 0b00001}, //  1, 2, 3, 4, 5   9
       {0b00001, 0b00001}  //  1, 2, 3, 4, 5   10 Never looked up
};



/*
uint8_t get_asserted_en_and_mode(CapBank* banks, uint8_t num_banks) {
    const uint8_t SER_MODE_STATE = 0;
    const uint8_t PAR_MODE_STATE = 1;
    const uint8_t CONNECTED_EN_STATE = 1;
    const uint8_t DISCONNECTED_EN_STATE = 0;

    //uint16_t pin_state = 0;
    uint8_t pin_asserted_count = 0;

    for (uint8_t i = 0; i < num_banks; i++) {
        banks[i].bypassMask = 0;
        switch (banks[i].state) {
            case DISCONNECTED_SER:
                //pin_state |= DISCONNECTED_EN_STATE  << (i*2);
                //pin_state |= SER_MODE_STATE         << (i*2 + 1);
                pin_asserted_count += DISCONNECTED_EN_STATE;
                pin_asserted_count += SER_MODE_STATE;
                break;
            case DISCONNECTED_PAR:
                //pin_state |= DISCONNECTED_EN_STATE  << (i*2);
                //pin_state |= PAR_MODE_STATE         << (i*2 + 1);
                pin_asserted_count += DISCONNECTED_EN_STATE;
                pin_asserted_count += PAR_MODE_STATE;
                break;
            case CONNECTED_SER:
                //pin_state |= CONNECTED_EN_STATE     << (i*2);
                //pin_state |= SER_MODE_STATE         << (i*2 + 1);
                pin_asserted_count += CONNECTED_EN_STATE;
                pin_asserted_count += SER_MODE_STATE;
                break;
            case CONNECTED_PAR:
                //pin_state |= CONNECTED_EN_STATE     << (i*2);
                //pin_state |= PAR_MODE_STATE         << (i*2 + 1);
                pin_asserted_count += CONNECTED_EN_STATE;
                pin_asserted_count += PAR_MODE_STATE;
                break;
            default:
                //pin_state |= DISCONNECTED_EN_STATE  << (i*2);
                //pin_state |= SER_MODE_STATE         << (i*2 + 1);
                pin_asserted_count += DISCONNECTED_EN_STATE;
                pin_asserted_count += SER_MODE_STATE;
                break;
        }
    }
    return pin_asserted_count;
}
*/

void IS_B5_SET_EN(CapBank* bank) {
	if (bank->bankNum == 5) {
		io_exp_port_1_set_bits(IO_EXP_PORT_1_5B_EN_MASK);
	} else {
		HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_SET);
	}
}

void IS_B5_RESET_EN(CapBank* bank) {
	if (bank->bankNum == 5) {
		io_exp_port_1_clear_bits(IO_EXP_PORT_1_5B_EN_MASK);
	} else {
		HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_RESET);
	}
}

void initCapBank(CapBank* bank){
#if NOT_ENOUGH_IO == 1
    // Init bank to series mode and disconnected
    IS_B5_RESET_EN(bank);
    HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
    bank->state = DISCONNECTED_SER;
    return;
#else
    // Init bank to series mode and disconnected
    //*(bank->enPort) &= ~(bank->enMask);
    //*(bank->modePort) &= ~(bank->modeMask);
    HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
    bank->state = DISCONNECTED_SER;
    return;
#endif
}

void setCapBankState(CapBank* bank, CapBankState state){
#if NOT_ENOUGH_IO == 1
    switch(state){
        case DISCONNECTED_SER:
            IS_B5_RESET_EN(bank);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
            break;
        case DISCONNECTED_PAR:
            IS_B5_RESET_EN(bank);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_SET);
            break;
        case CONNECTED_SER:
            IS_B5_SET_EN(bank);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
            break;
        case CONNECTED_PAR:
            IS_B5_SET_EN(bank);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_SET);
            break;
        default:
            IS_B5_RESET_EN(bank);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
            bank->state = DISCONNECTED_SER;
            return;
    }
    bank->state = state;
    return;
#else
    switch(state){
        case DISCONNECTED_SER:
            //*(bank->enPort) &= ~(bank->enMask);
            HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_RESET);
            //*(bank->modePort) &= ~(bank->modeMask);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
            break;
        case DISCONNECTED_PAR:
            //*(bank->enPort) &= ~(bank->enMask);
            HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_RESET);
            //*(bank->modePort) |= bank->modeMask;
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_SET);
            break;
        case CONNECTED_SER:
            //*(bank->enPort) |= bank->enMask;
            HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_SET);
            //*(bank->modePort) &= ~(bank->modeMask);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
            break;
        case CONNECTED_PAR:
            //*(bank->enPort) |= bank->enMask;
            HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_SET);
            //*(bank->modePort) |= bank->modeMask;
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_SET);
            break;
        default:
            //*(bank->enPort) &= ~(bank->enMask);
            HAL_GPIO_WritePin(bank->enPort, bank->enMask, GPIO_PIN_RESET);
            //*(bank->modePort) &= ~(bank->modeMask);
            HAL_GPIO_WritePin(bank->modePort, bank->modeMask, GPIO_PIN_RESET);
            bank->state = DISCONNECTED_SER;
            return;
    }
    bank->state = state;
    return;
#endif
}

// Increases bank capacitance:
// DISCONNECTED_SER -> CONNECTED_SER -> CONNECTED_PAR
// Returns 1 on successful bank expansion, 0 if bank is already max size
// Doesn't support DISCONNECTED_PAR. Will sit in while(1) if it encounters it
uint8_t expandCapBank3State(CapBank* bank){
    switch(bank->state){
        case DISCONNECTED_SER:
            setCapBankState(bank, CONNECTED_SER);
            return 1;
        case CONNECTED_SER:
            setCapBankState(bank, CONNECTED_PAR);
            return 1;
        case CONNECTED_PAR:
            return 0;
        default:
            while(1);
    }
}

// Decreases bank capacitance:
// CONNECTED_PAR -> CONNECTED_SER -> DISCONNECTED_SER
// Returns 1 on successful bank contraction, 0 if bank is already min size
// Doesn't support DISCONNECTED_PAR. Will sit in while(1) if it encounters it
uint8_t contractCapBank3State(CapBank* bank){
    switch(bank->state){
        case CONNECTED_PAR:
            setCapBankState(bank, CONNECTED_SER);
            return 1;
        case CONNECTED_SER:
            setCapBankState(bank, DISCONNECTED_SER);
            return 2; 	// Will be handled differently, since a disconnect should not start a cool-down phase
        case DISCONNECTED_SER:
            return 0;
        default:
            while(1);
    }
}

void set_bypass_expand(size_t bankState) {
    uint8_t in_bypass_bits = EXPAND_BYPASS_LUT[bankState][0];
    uint8_t out_bypass_bits = EXPAND_BYPASS_LUT[bankState][1];

    // Chip enable bits are inverted
    in_bypass_bits = IO_EXP_PORT_0_BYPASS_MASK & ~in_bypass_bits;
    out_bypass_bits = IO_EXP_PORT_1_BYPASS_MASK & ~out_bypass_bits;

    io_exp_port_0_change_bits(IO_EXP_PORT_0_BYPASS_MASK, in_bypass_bits);
    io_exp_port_1_change_bits(IO_EXP_PORT_1_BYPASS_MASK, out_bypass_bits);
}

void set_bypass_contract(size_t bankState) {
    uint8_t in_bypass_bits = CONTRACT_BYPASS_LUT[bankState][0];
    uint8_t out_bypass_bits = CONTRACT_BYPASS_LUT[bankState][1];

    // Chip enable bits are inverted
	in_bypass_bits = IO_EXP_PORT_0_BYPASS_MASK & ~in_bypass_bits;
	out_bypass_bits = IO_EXP_PORT_1_BYPASS_MASK & ~out_bypass_bits;

    io_exp_port_0_change_bits(IO_EXP_PORT_0_BYPASS_MASK, in_bypass_bits);
    io_exp_port_1_change_bits(IO_EXP_PORT_1_BYPASS_MASK, out_bypass_bits);
}
