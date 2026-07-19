#include "bus.h"
#include <iostream>

//test function to load a program into the bus memory

int main(){
    Bus bus;

    //try reading and writing to the bus
    bus.write(0x0, 0xFF);
    std::cout << "Reading from 0x0: " << (int)bus.read(0x0) << std::endl;
    bus.write(0x0, 0x00);
    std::cout << "Reading from 0x0: " << (int)bus.read(0x0) << std::endl;
}