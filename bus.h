#ifndef BUS_H
#define BUS_H



#include <stdint.h>

class Bus{
    public:
        uint8_t read(uint16_t address);
        void write(uint16_t address, uint8_t value);

    private:
      uint8_t ram[65536];
};


//int load_program(uint16_t address); //load program from specifica address

#endif 