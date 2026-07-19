#include "cpu.h"

cpu6502::cpu6502(Bus* bus) : bus(bus) {
    A = 0x0;
    X = 0x0;
    Y = 0x0;
    SP = 0x0;
    P = 0x0; 
    PC = 0x0;
}


void cpu6502::set_Flag(uint8_t flag,bool value){
    if (value){
        P |= flag; //set the flag in P register (this means it does not change the other bits in P register)
    }else{
        P &= ~flag; //remove the flag from P register
    }
}

bool cpu6502::get_Flag(uint8_t flag){
    return (P & flag); //check if the flag is set in P register
}


/*
    what is actually happening is that im checking the specific position of 0 or 1 in the P register and then returning the value of that specific position.

    say -   010010010
    let the flag(which is a mask) be 010000000
    then the result of P & flag will be 010000000 which is greater than 0 so it will return 1

    now for setting the value - 

    010010010
OR  001000000
=   011000000

    now for removing the value - 

    010010010
AND 101111111  (~01000000 = 101111111) (whaere 01000000 is the flag)
=   000010010

*/



void cpu6502::reset(){
    A = 0x0;
    X = 0x0;
    Y = 0x0;

    SP = 0xFD; //stack pointer is set to 0xFD
    P = 0x24; //set the P register to 0x24
    
    PC = (bus->read(0xFFFC)) | (bus->read(0xFFFD) << 8); //set the program counter to the address stored in 0xFFFC and 0xFFFD
}