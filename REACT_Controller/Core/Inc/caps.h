#ifndef CAPS_H_
#define CAPS_H_

#include <stdint.h>
#include "main.h"

// Port direction reg address is (port output reg address + OUT_DIR_OFFSET)
#define OUT_DIR_OFFSET 0x01 // With uint32 pointer arithmetic, this is a offset of 4 addresses

typedef enum CapBankState{
    DISCONNECTED_SER,
    DISCONNECTED_PAR,
    CONNECTED_SER,
    CONNECTED_PAR
} CapBankState;

typedef struct CapBank{
    uint8_t bankNum;
    GPIO_TypeDef* enPort;
    uint32_t enMask;
    GPIO_TypeDef* modePort;
    uint32_t modeMask;
    uint8_t bypassMask;
    CapBankState state;
} CapBank;

void initCapBank(CapBank* bank);
void setCapBankState(CapBank* bank, CapBankState state);
uint8_t expandCapBank3State(CapBank* bank);
uint8_t contractCapBank3State(CapBank* bank);
void set_bypass_expand(size_t bankState);
void set_bypass_contract(size_t bankState);

#endif /* CAPS_H_ */
