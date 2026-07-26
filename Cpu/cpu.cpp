#include "cpu.h"
#include "../bus.h"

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


void cpu6502::fetch(){
    fetched_opcode = bus->read(PC); //fetch the opcode from the address stored in the program counter
    PC++; //increment the program counter to point to the next instruction
}


void cpu6502::decode(){
    currentOpcode = static_cast<opcode>(fetched_opcode); //cast the fetched opcode to the opcode enum
}

void cpu6502::execute(){
    switch(currentOpcode){
        //====================LDA========================
        case opcode::LDA_IMMEDIATE:{
            A = bus->read(PC); //read the next byte from the program counter [into the A register]
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0)); //set the zero flag if A is 0
            set_Flag(FLAG_NEGATIVE, (A & 0x80)); //set the negative flag if A is negative
            break;
        }
        case opcode::LDA_ZERO_PAGE:{
            A = bus->read(bus->read(PC)); //read the next byte from the program counter [into the A register] and use it as an address to read from
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0)); //set the zero flag if A is 0
            set_Flag(FLAG_NEGATIVE, (A & 0x80)); //set the negative flag if A is negative
            break;
        }
        case opcode::LDA_ABSOLUTE:{
            //16-bit address is stored in the next two bytes of the program counter
            A = bus->read(bus->read(PC) | (bus->read(PC + 1) << 8)); //read the next two bytes from the program counter [into the A register] and use them as an address to read from
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0)); //set the zero flag if A is 0
            set_Flag(FLAG_NEGATIVE, (A & 0x80)); //set the negative flag if A is negative
            break;
        }  
        case opcode::LDA_ZERO_PAGE_X:{
            A = bus->read((bus->read(PC) + X) & 0xFF); //read the next byte from the program counter [into the A register] and use it as an address to read from, adding the value of the X register and wrapping around if necessary
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80));
            break;
        } 
        case opcode::LDA_ABSOLUTE_X:{
            A = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + X); //read the next two bytes from the program counter [into the A register] and use them as an address to read from, adding the value of the X register
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80));
            break;
        }
        case opcode::LDA_ABSOLUTE_Y:{
            A = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y); //read the next two bytes from the program counter [into the A register] and use them as an address to read from, adding the value of the Y register
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80));
            break;
        }
        case opcode::LDA_INDIRECT_X:{
            uint8_t zero_page_address = (bus->read(PC) + X) & 0xFF; //read the next byte from the program counter and add the value of the X register, wrapping around if necessary
            uint16_t address = bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8); //read the two bytes from the zero page address and use them as an address to read from
            A = bus->read(address); //read the value from the address into the A register
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80));
            break;
        }
        case opcode::LDA_INDIRECT_Y:{
            uint8_t zero_page_address = bus->read(PC); //read the next byte from the program counter
            uint16_t address = (bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8)) + Y; //read the two bytes from the zero page address and use them as an address to read from, adding the value of the Y register
            A = bus->read(address); //read the value from the address into the A register
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80));
            break;
        }
        //===============================================
        //====================LDX========================
        //===============================================
        case opcode::LDX_IMMEDIATE:{
            X = bus->read(PC); //read the next byte from the program counter [into the X register]
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (X == 0)); //set the zero flag if X is 0
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); //set the negative flag if X is negative
            break;
        }
        case opcode::LDX_ZERO_PAGE:{
            X = bus->read(bus->read(PC)); //read the next byte from the program counter [into the X register] and use it as an address to read from
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (X == 0)); //set the zero flag if X is 0
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); //set the negative flag if X is negative
            break;
        }
        case opcode::LDX_ABSOLUTE:{
            //16-bit address is stored in the next two bytes of the program counter
            X = bus->read(bus->read(PC) | (bus->read(PC + 1) << 8)); //read the next two bytes from the program counter [into the X register] and use them as an address to read from
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (X == 0)); //set the zero flag if X is 0
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); //set the negative flag if X is negative
            break;
        }
        case opcode::LDX_ABSOLUTE_Y:{
            X = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y); //read the next two bytes from the program counter [into the X register] and use them as an address to read from, adding the value of the Y register
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (X == 0));
            set_Flag(FLAG_NEGATIVE, (X & 0x80));
            break;
        }
        case opcode::LDX_ZERO_PAGE_Y:{
            uint8_t zero_page_address = bus->read(PC); //read the next byte from the program counter
            uint16_t address = (bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8)) + Y; //read the two bytes from the zero page address and use them as an address to read from, adding the value of the Y register
            X = bus->read(address); //read the value from the address into the X register
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (X == 0));
            set_Flag(FLAG_NEGATIVE, (X & 0x80));
            break;
        }

        //===============================================
        //====================LDY========================
        //===============================================
        case opcode::LDY_IMMEDIATE:{
            Y = bus->read(PC); //read the next byte from the program counter [into the Y register]
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (Y == 0)); //set the zero flag if Y is 0
            set_Flag(FLAG_NEGATIVE, (Y & 0x80)); //set the negative flag if Y is negative
            break;
        }
        case opcode::LDY_ZERO_PAGE:{
            Y = bus->read(bus->read(PC)); //read the next byte from the program counter [into the Y register] and use it as an address to read from
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (Y == 0)); //set the zero flag if Y is 0
            set_Flag(FLAG_NEGATIVE, (Y & 0x80)); //set the negative flag if Y is negative
            break;
        }
        case opcode::LDY_ABSOLUTE:{
            //16-bit address is stored in the next two bytes of the program counter
            Y = bus->read(bus->read(PC) | (bus->read(PC + 1) << 8)); //read the next two bytes from the program counter [into the Y register] and use them as an address to read from
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (Y == 0)); //set the zero flag if Y is 0
            set_Flag(FLAG_NEGATIVE, (Y & 0x80)); //set the negative flag if Y is negative
            break;
        }
        case opcode::LDY_ABSOLUTE_X:{
            Y = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y); //read the next two bytes from the program counter [into the Y register] and use them as an address to read from, adding the value of the Y register
            PC += 2; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (Y == 0));
            set_Flag(FLAG_NEGATIVE, (Y & 0x80));
            break;
        }
        case opcode::LDY_ZERO_PAGE_X:{
            uint8_t zero_page_address = bus->read(PC); //read the next byte from the program counter
            uint16_t address = (bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8)) + Y; //read the two bytes from the zero page address and use them as an address to read from, adding the value of the Y register
            Y = bus->read(address); //read the value from the address into the Y register
            PC++; //increment the program counter to point to the next instruction
            set_Flag(FLAG_ZERO, (Y == 0));
            set_Flag(FLAG_NEGATIVE, (Y & 0x80));
            break;
        }

        //===============================================
        //====================STA========================
        //===============================================
        case opcode::STA_ZERO_PAGE:{
            bus->write(bus->read(PC), A); //write the value of the A register to the address specified by the next byte in the program counter
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STA_ABSOLUTE:{
            //16-bit address is stored in the next two bytes of the program counter
            bus->write(bus->read(PC) | (bus->read(PC + 1) << 8), A); //write the value of the A register to the address specified by the next two bytes in the program counter
            PC += 2; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STA_ZERO_PAGE_X:{
            bus->write((bus->read(PC) + X) & 0xFF, A); //write the value of the A register to the address specified by the next byte in the program counter, adding the value of the X register and wrapping around if necessary
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STA_ABSOLUTE_X:{
            bus->write((bus->read(PC) | (bus->read(PC + 1) << 8)) + X, A); //write the value of the A register to the address specified by the next two bytes in the program counter, adding the value of the X register
            PC += 2; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STA_ABSOLUTE_Y:{
            bus->write((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y, A); //write the value of the A register to the address specified by the next two bytes in the program counter, adding the value of the Y register
            PC += 2; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STA_INDIRECT_X:{
            uint8_t zero_page_address = (bus->read(PC) + X) & 0xFF; //read the next byte from the program counter and add the value of the X register, wrapping around if necessary
            uint16_t address = bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8); //read the two bytes from the zero page address and use them as an address to write to
            bus->write(address, A); //write the value of the A register to the address
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STA_INDIRECT_Y:{
            uint8_t zero_page_address = bus->read(PC); //read the next byte from the program counter
            uint16_t address = (bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8)) + Y; //read the two bytes from the zero page address and use them as an address to write to, adding the value of the Y register
            bus->write(address, A); //write the value of the A register to the address
            PC++; //increment the program counter to point to the next instruction
            break;
        }

        //===============================================
        //====================STX========================
        //===============================================
        case opcode::STX_ZERO_PAGE:{
            bus->write(bus->read(PC), X); //write the value of the X register to the address specified by the next byte in the program counter
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STX_ABSOLUTE:{
            //16-bit address is stored in the next two bytes of the program counter
            bus->write(bus->read(PC) | (bus->read(PC + 1) << 8), X); //write the value of the X register to the address specified by the next two bytes in the program counter
            PC += 2; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STX_ZERO_PAGE_Y:{
            bus->write((bus->read(PC) + Y) & 0xFF, X); //write the value of the X register to the address specified by the next byte in the program counter, adding the value of the Y register and wrapping around if necessary
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        //===============================================
        //====================STY========================
        //===============================================
        case opcode::STY_ZERO_PAGE:{
            bus->write(bus->read(PC), Y); //write the value of the Y register to the address specified by the next byte in the program counter
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STY_ABSOLUTE:{
            //16-bit address is stored in the next two bytes of the program counter
            bus->write(bus->read(PC) | (bus->read(PC + 1) << 8), Y); //write the value of the Y register to the address specified by the next two bytes in the program counter
            PC += 2; //increment the program counter to point to the next instruction
            break;
        }
        case opcode::STY_ZERO_PAGE_X:{
            bus->write((bus->read(PC) + X) & 0xFF, Y); //write the value of the Y register to the address specified by the next byte in the program counter, adding the value of the X register and wrapping around if necessary
            PC++; //increment the program counter to point to the next instruction
            break;
        }
        //===============================================
        //=========== Transfer instruction===============
        //===============================================
        case opcode::TAX:{
            X = A;
            set_Flag(FLAG_ZERO, (X == 0));
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); 
            break;
        }
        case opcode::TAY:{
            Y = A;
            set_Flag(FLAG_ZERO, (Y == 0));
            set_Flag(FLAG_NEGATIVE, (Y & 0x80)); 
            break;
        }
        case opcode::TXA:{
            A = X;
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80)); 
            break;
        }
        case opcode::TYA:{
            A = Y;
            set_Flag(FLAG_ZERO, (A == 0));
            set_Flag(FLAG_NEGATIVE, (A & 0x80)); 
            break;
        }
        case opcode::TSX:{
            X = SP;
            set_Flag(FLAG_ZERO, (X == 0));
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); 
            break;
        }
        case opcode::TXS:{
            SP = X;
            break;
        }
        //===============================================
        //============Increment Decrement================
        //===============================================
        case opcode::INX:{
            X++;
            set_Flag(FLAG_ZERO, (X == 0));
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); 
            break;
        }
        case opcode::INY:{
            Y++;
            set_Flag(FLAG_ZERO, (Y == 0));
            set_Flag(FLAG_NEGATIVE, (Y & 0x80)); 
            break;
        }
        case opcode::DEX:{
            X--;
            set_Flag(FLAG_ZERO, (X == 0));
            set_Flag(FLAG_NEGATIVE, (X & 0x80)); 
            break;
        }
        case opcode::DEY:{
            Y--;
            set_Flag(FLAG_ZERO, (Y == 0));
            set_Flag(FLAG_NEGATIVE, (Y & 0x80)); 
            break;
        }
        //===============================================
        //====================NOP========================
        //===============================================
        case opcode::NOP:{
            break;
        }
        
        default:{
            break;
        }
    }
}

void cpu6502::run(){
    while(true){
        fetch();
        decode();
        execute();
    }
}