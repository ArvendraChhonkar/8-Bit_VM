#include "bus.h"

uint8_t Bus::read(uint16_t address) {
    return ram[address];
}

void Bus::write(uint16_t address, uint8_t value) {
    ram[address] = value;
}   