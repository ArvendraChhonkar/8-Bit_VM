#include "cpu.h"
#include "../bus.h"

cpu6502::cpu6502(Bus *bus) : bus(bus)
{
    A = 0x0;
    X = 0x0;
    Y = 0x0;
    SP = 0x0;
    P = 0x0;
    PC = 0x0;
}

void cpu6502::set_Flag(uint8_t flag, bool value)
{
    if (value)
    {
        P |= flag; // set the flag in P register (this means it does not change the other bits in P register)
    }
    else
    {
        P &= ~flag; // remove the flag from P register
    }
}

bool cpu6502::get_Flag(uint8_t flag)
{
    return (P & flag); // check if the flag is set in P register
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

void cpu6502::reset()
{
    A = 0x0;
    X = 0x0;
    Y = 0x0;

    SP = 0xFD; // stack pointer is set to 0xFD
    P = 0x24;  // set the P register to 0x24

    PC = (bus->read(0xFFFC)) | (bus->read(0xFFFD) << 8); // set the program counter to the address stored in 0xFFFC and 0xFFFD
}

void cpu6502::fetch()
{
    fetched_opcode = bus->read(PC); // fetch the opcode from the address stored in the program counter
    PC++;                           // increment the program counter to point to the next instruction
}

void cpu6502::decode()
{
    currentOpcode = static_cast<opcode>(fetched_opcode); // cast the fetched opcode to the opcode enum
}

void cpu6502::execute()
{
    switch (currentOpcode)
    {
    //====================LDA========================
    case opcode::LDA_IMMEDIATE:
    {
        A = bus->read(PC);                   // read the next byte from the program counter [into the A register]
        PC++;                                // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));       // set the zero flag if A is 0
        set_Flag(FLAG_NEGATIVE, (A & 0x80)); // set the negative flag if A is negative
        break;
    }
    case opcode::LDA_ZERO_PAGE:
    {
        A = bus->read(bus->read(PC));        // read the next byte from the program counter [into the A register] and use it as an address to read from
        PC++;                                // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));       // set the zero flag if A is 0
        set_Flag(FLAG_NEGATIVE, (A & 0x80)); // set the negative flag if A is negative
        break;
    }
    case opcode::LDA_ABSOLUTE:
    {
        // 16-bit address is stored in the next two bytes of the program counter
        A = bus->read(bus->read(PC) | (bus->read(PC + 1) << 8)); // read the next two bytes from the program counter [into the A register] and use them as an address to read from
        PC += 2;                                                 // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));                           // set the zero flag if A is 0
        set_Flag(FLAG_NEGATIVE, (A & 0x80));                     // set the negative flag if A is negative
        break;
    }
    case opcode::LDA_ZERO_PAGE_X:
    {
        A = bus->read((bus->read(PC) + X) & 0xFF); // read the next byte from the program counter [into the A register] and use it as an address to read from, adding the value of the X register and wrapping around if necessary
        PC++;                                      // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::LDA_ABSOLUTE_X:
    {
        A = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + X); // read the next two bytes from the program counter [into the A register] and use them as an address to read from, adding the value of the X register
        PC += 2;                                                       // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::LDA_ABSOLUTE_Y:
    {
        A = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y); // read the next two bytes from the program counter [into the A register] and use them as an address to read from, adding the value of the Y register
        PC += 2;                                                       // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::LDA_INDIRECT_X:
    {
        uint8_t zero_page_address = (bus->read(PC) + X) & 0xFF;                                             // read the next byte from the program counter and add the value of the X register, wrapping around if necessary
        uint16_t address = bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8); // read the two bytes from the zero page address and use them as an address to read from
        A = bus->read(address);                                                                             // read the value from the address into the A register
        PC++;                                                                                               // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::LDA_INDIRECT_Y:
    {
        uint8_t zero_page_address = bus->read(PC);                                                                // read the next byte from the program counter
        uint16_t address = (bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8)) + Y; // read the two bytes from the zero page address and use them as an address to read from, adding the value of the Y register
        A = bus->read(address);                                                                                   // read the value from the address into the A register
        PC++;                                                                                                     // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    //===============================================
    //====================LDX========================
    //===============================================
    case opcode::LDX_IMMEDIATE:
    {
        X = bus->read(PC);                   // read the next byte from the program counter [into the X register]
        PC++;                                // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (X == 0));       // set the zero flag if X is 0
        set_Flag(FLAG_NEGATIVE, (X & 0x80)); // set the negative flag if X is negative
        break;
    }
    case opcode::LDX_ZERO_PAGE:
    {
        X = bus->read(bus->read(PC));        // read the next byte from the program counter [into the X register] and use it as an address to read from
        PC++;                                // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (X == 0));       // set the zero flag if X is 0
        set_Flag(FLAG_NEGATIVE, (X & 0x80)); // set the negative flag if X is negative
        break;
    }
    case opcode::LDX_ABSOLUTE:
    {
        // 16-bit address is stored in the next two bytes of the program counter
        X = bus->read(bus->read(PC) | (bus->read(PC + 1) << 8)); // read the next two bytes from the program counter [into the X register] and use them as an address to read from
        PC += 2;                                                 // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (X == 0));                           // set the zero flag if X is 0
        set_Flag(FLAG_NEGATIVE, (X & 0x80));                     // set the negative flag if X is negative
        break;
    }
    case opcode::LDX_ABSOLUTE_Y:
    {
        X = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y); // read the next two bytes from the program counter [into the X register] and use them as an address to read from, adding the value of the Y register
        PC += 2;                                                       // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (X == 0));
        set_Flag(FLAG_NEGATIVE, (X & 0x80));
        break;
    }
    case opcode::LDX_ZERO_PAGE_Y:
    {
        uint8_t zp = (bus->read(PC) + Y) & 0xFF; // wrap inside zero page
        X = bus->read(zp);
        PC++;
        set_Flag(FLAG_ZERO, (X == 0));
        set_Flag(FLAG_NEGATIVE, (X & 0x80));
        break;
    }

    //===============================================
    //====================LDY========================
    //===============================================
    case opcode::LDY_IMMEDIATE:
    {
        Y = bus->read(PC);                   // read the next byte from the program counter [into the Y register]
        PC++;                                // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (Y == 0));       // set the zero flag if Y is 0
        set_Flag(FLAG_NEGATIVE, (Y & 0x80)); // set the negative flag if Y is negative
        break;
    }
    case opcode::LDY_ZERO_PAGE:
    {
        Y = bus->read(bus->read(PC));        // read the next byte from the program counter [into the Y register] and use it as an address to read from
        PC++;                                // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (Y == 0));       // set the zero flag if Y is 0
        set_Flag(FLAG_NEGATIVE, (Y & 0x80)); // set the negative flag if Y is negative
        break;
    }
    case opcode::LDY_ABSOLUTE:
    {
        // 16-bit address is stored in the next two bytes of the program counter
        Y = bus->read(bus->read(PC) | (bus->read(PC + 1) << 8)); // read the next two bytes from the program counter [into the Y register] and use them as an address to read from
        PC += 2;                                                 // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (Y == 0));                           // set the zero flag if Y is 0
        set_Flag(FLAG_NEGATIVE, (Y & 0x80));                     // set the negative flag if Y is negative
        break;
    }
    case opcode::LDY_ABSOLUTE_X:
    {
        Y = bus->read((bus->read(PC) | (bus->read(PC + 1) << 8)) + X); // read the next two bytes from the program counter [into the Y register] and use them as an address to read from, adding the value of the Y register
        PC += 2;                                                       // increment the program counter to point to the next instruction
        set_Flag(FLAG_ZERO, (Y == 0));
        set_Flag(FLAG_NEGATIVE, (Y & 0x80));
        break;
    }
    case opcode::LDY_ZERO_PAGE_X:
    {
        uint8_t zp = (bus->read(PC) + X) & 0xFF; // wrap inside zero page
        Y = bus->read(zp);                       // load Y from that byte
        PC++;
        set_Flag(FLAG_ZERO, (Y == 0));
        set_Flag(FLAG_NEGATIVE, (Y & 0x80));
        break;
    }

    //===============================================
    //====================STA========================
    //===============================================
    case opcode::STA_ZERO_PAGE:
    {
        bus->write(bus->read(PC), A); // write the value of the A register to the address specified by the next byte in the program counter
        PC++;                         // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STA_ABSOLUTE:
    {
        // 16-bit address is stored in the next two bytes of the program counter
        bus->write(bus->read(PC) | (bus->read(PC + 1) << 8), A); // write the value of the A register to the address specified by the next two bytes in the program counter
        PC += 2;                                                 // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STA_ZERO_PAGE_X:
    {
        bus->write((bus->read(PC) + X) & 0xFF, A); // write the value of the A register to the address specified by the next byte in the program counter, adding the value of the X register and wrapping around if necessary
        PC++;                                      // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STA_ABSOLUTE_X:
    {
        bus->write((bus->read(PC) | (bus->read(PC + 1) << 8)) + X, A); // write the value of the A register to the address specified by the next two bytes in the program counter, adding the value of the X register
        PC += 2;                                                       // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STA_ABSOLUTE_Y:
    {
        bus->write((bus->read(PC) | (bus->read(PC + 1) << 8)) + Y, A); // write the value of the A register to the address specified by the next two bytes in the program counter, adding the value of the Y register
        PC += 2;                                                       // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STA_INDIRECT_X:
    {
        uint8_t zero_page_address = (bus->read(PC) + X) & 0xFF;                                             // read the next byte from the program counter and add the value of the X register, wrapping around if necessary
        uint16_t address = bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8); // read the two bytes from the zero page address and use them as an address to write to
        bus->write(address, A);                                                                             // write the value of the A register to the address
        PC++;                                                                                               // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STA_INDIRECT_Y:
    {
        uint8_t zero_page_address = bus->read(PC);                                                                // read the next byte from the program counter
        uint16_t address = (bus->read(zero_page_address) | (bus->read((zero_page_address + 1) & 0xFF) << 8)) + Y; // read the two bytes from the zero page address and use them as an address to write to, adding the value of the Y register
        bus->write(address, A);                                                                                   // write the value of the A register to the address
        PC++;                                                                                                     // increment the program counter to point to the next instruction
        break;
    }

    //===============================================
    //====================STX========================
    //===============================================
    case opcode::STX_ZERO_PAGE:
    {
        bus->write(bus->read(PC), X); // write the value of the X register to the address specified by the next byte in the program counter
        PC++;                         // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STX_ABSOLUTE:
    {
        // 16-bit address is stored in the next two bytes of the program counter
        bus->write(bus->read(PC) | (bus->read(PC + 1) << 8), X); // write the value of the X register to the address specified by the next two bytes in the program counter
        PC += 2;                                                 // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STX_ZERO_PAGE_Y:
    {
        bus->write((bus->read(PC) + Y) & 0xFF, X); // write the value of the X register to the address specified by the next byte in the program counter, adding the value of the Y register and wrapping around if necessary
        PC++;                                      // increment the program counter to point to the next instruction
        break;
    }
    //===============================================
    //====================STY========================
    //===============================================
    case opcode::STY_ZERO_PAGE:
    {
        bus->write(bus->read(PC), Y); // write the value of the Y register to the address specified by the next byte in the program counter
        PC++;                         // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STY_ABSOLUTE:
    {
        // 16-bit address is stored in the next two bytes of the program counter
        bus->write(bus->read(PC) | (bus->read(PC + 1) << 8), Y); // write the value of the Y register to the address specified by the next two bytes in the program counter
        PC += 2;                                                 // increment the program counter to point to the next instruction
        break;
    }
    case opcode::STY_ZERO_PAGE_X:
    {
        bus->write((bus->read(PC) + X) & 0xFF, Y); // write the value of the Y register to the address specified by the next byte in the program counter, adding the value of the X register and wrapping around if necessary
        PC++;                                      // increment the program counter to point to the next instruction
        break;
    }
    //===============================================
    //=========== Transfer instruction===============
    //===============================================
    case opcode::TAX:
    {
        X = A;
        set_Flag(FLAG_ZERO, (X == 0));
        set_Flag(FLAG_NEGATIVE, (X & 0x80));
        break;
    }
    case opcode::TAY:
    {
        Y = A;
        set_Flag(FLAG_ZERO, (Y == 0));
        set_Flag(FLAG_NEGATIVE, (Y & 0x80));
        break;
    }
    case opcode::TXA:
    {
        A = X;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::TYA:
    {
        A = Y;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::TSX:
    {
        X = SP;
        set_Flag(FLAG_ZERO, (X == 0));
        set_Flag(FLAG_NEGATIVE, (X & 0x80));
        break;
    }
    case opcode::TXS:
    {
        SP = X;
        break;
    }
    //===============================================
    //====================CMP========================
    //===============================================
    case opcode::CMP_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_ZERO_PAGE_X:
    {
        uint8_t value = bus->read((bus->read(PC) + X) & 0xFF);
        PC++;
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_ABSOLUTE_Y:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + Y;
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_INDIRECT_X:
    {
        uint8_t zero_page_addr = (bus->read(PC) + X) & 0xFF;
        uint16_t address = bus->read(zero_page_addr) | (bus->read((zero_page_addr + 1) & 0xFF) << 8);
        PC++;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    case opcode::CMP_INDIRECT_Y:
    {
        uint8_t zero_page_addr = bus->read(PC);
        uint16_t address = (bus->read((zero_page_addr + 1) & 0xFF) << 8) | bus->read(zero_page_addr);
        address += Y;
        PC++;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (A >= value));
        set_Flag(FLAG_ZERO, (A == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - value) & 0x80);
        break;
    }
    //===============================================
    //====================CPX========================
    //===============================================
    case opcode::CPX_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        set_Flag(FLAG_CARRY, (X >= value));
        set_Flag(FLAG_ZERO, (X == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(X - value) & 0x80);
        break;
    }
    case opcode::CPX_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        set_Flag(FLAG_CARRY, (X >= value));
        set_Flag(FLAG_ZERO, (X == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(X - value) & 0x80);
        break;
    }
    case opcode::CPX_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (X >= value));
        set_Flag(FLAG_ZERO, (X == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(X - value) & 0x80);
        break;
    }
    //===============================================
    //====================CPY========================
    //===============================================
    case opcode::CPY_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        set_Flag(FLAG_CARRY, (Y >= value));
        set_Flag(FLAG_ZERO, (Y == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(Y - value) & 0x80);
        break;
    }
    case opcode::CPY_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        set_Flag(FLAG_CARRY, (Y >= value));
        set_Flag(FLAG_ZERO, (Y == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(Y - value) & 0x80);
        break;
    }
    case opcode::CPY_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (Y >= value));
        set_Flag(FLAG_ZERO, (Y == value));
        set_Flag(FLAG_NEGATIVE, (uint8_t)(Y - value) & 0x80);
        break;
    }
    //===============================================
    //====================Branching==================
    //===============================================
    case opcode::BPL:
    {
        if (!get_Flag(FLAG_NEGATIVE))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BMI:
    {
        if (get_Flag(FLAG_NEGATIVE))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BVC:
    {
        if (!get_Flag(FLAG_OVERFLOW))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BVS:
    {
        if (get_Flag(FLAG_OVERFLOW))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BCC:
    {
        if (!get_Flag(FLAG_CARRY))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BCS:
    {
        if (get_Flag(FLAG_CARRY))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BEQ:
    {
        if (get_Flag(FLAG_ZERO))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }
    case opcode::BNE:
    {
        if (!get_Flag(FLAG_ZERO))
        {
            int8_t offset = static_cast<int8_t>(bus->read(PC));
            PC++;
            PC += offset;
        }
        else
        {
            PC++;
        }
        break;
    }

    //===============================================
    //===================Logical Operations==================
    //===============================================
    case opcode::AND_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_ZERO_PAGE_X:
    {
        uint8_t value = bus->read((bus->read(PC) + X) & 0xFF);
        PC++;
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_ABSOLUTE_Y:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + Y;
        PC += 2;
        uint8_t value = bus->read(address);
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_INDIRECT_X:
    {
        uint8_t zero_page_addr = (bus->read(PC) + X) & 0xFF;
        uint16_t address = bus->read(zero_page_addr) | (bus->read((zero_page_addr + 1) & 0xFF) << 8);
        PC++;
        uint8_t value = bus->read(address);
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::AND_INDIRECT_Y:
    {
        uint8_t zero_page_addr = bus->read(PC);
        uint16_t address = (bus->read((zero_page_addr + 1) & 0xFF) << 8) | bus->read(zero_page_addr);
        address += Y;
        PC++;
        uint8_t value = bus->read(address);
        A &= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }

    case opcode::ORA_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_ZERO_PAGE_X:
    {
        uint8_t value = bus->read((bus->read(PC) + X) & 0xFF);
        PC++;
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_ABSOLUTE_Y:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + Y;
        PC += 2;
        uint8_t value = bus->read(address);
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_INDIRECT_X:
    {
        uint8_t zero_page_addr = (bus->read(PC) + X) & 0xFF;
        uint16_t address = bus->read(zero_page_addr) | (bus->read((zero_page_addr + 1) & 0xFF) << 8);
        PC++;
        uint8_t value = bus->read(address);
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::ORA_INDIRECT_Y:
    {
        uint8_t zero_page_addr = bus->read(PC);
        uint16_t address = (bus->read((zero_page_addr + 1) & 0xFF) << 8) | bus->read(zero_page_addr);
        address += Y;
        PC++;
        uint8_t value = bus->read(address);
        A |= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }

    case opcode::EOR_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::EOR_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::EOR_ZERO_PAGE_X:
    {
        uint8_t value = bus->read((bus->read(PC) + X) & 0xFF);
        PC++;
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::EOR_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::EOR_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::EOR_ABSOLUTE_Y:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + Y;
        PC += 2;
        uint8_t value = bus->read(address);
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::EOR_INDIRECT_X:
    {
        uint8_t zero_page_addr = (bus->read(PC) + X) & 0xFF;
        uint16_t address = bus->read(zero_page_addr) | (bus->read((zero_page_addr + 1) & 0xFF) << 8);
        PC++;
        uint8_t value = bus->read(address);
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }

    case opcode::EOR_INDIRECT_Y:
    {
        uint8_t zero_page_addr = bus->read(PC);
        uint16_t address = (bus->read((zero_page_addr + 1) & 0xFF) << 8) | bus->read(zero_page_addr);
        address += Y;
        PC++;
        uint8_t value = bus->read(address);
        A ^= value;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }

    case opcode::BIT_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        set_Flag(FLAG_ZERO, (A & value) == 0);
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (value & 0x40) != 0);
        break;
    }
    case opcode::BIT_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_ZERO, (A & value) == 0);
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (value & 0x40) != 0);
        break;
    }

    //===============================================
    //===========Shift / Rotate Instructions=========
    //===============================================
    // asl
    case opcode::ASL_ACCUMULATOR:
    {
        set_Flag(FLAG_CARRY, (A & 0x80) != 0);
        A <<= 1;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80) != 0);
        break;
    }
    case opcode::ASL_ZERO_PAGE:
    {
        uint8_t address = bus->read(PC);
        PC++;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ASL_ZERO_PAGE_X:
    {
        uint8_t address = (bus->read(PC) + X) & 0xFF;
        PC++;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ASL_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ASL_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }

        // lsr

    case opcode::LSR_ACCUMULATOR:
    {
        set_Flag(FLAG_CARRY, (A & 0x01) != 0);
        A >>= 1;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80) != 0);
        break;
    }
    case opcode::LSR_ZERO_PAGE:
    {
        uint8_t address = bus->read(PC);
        PC++;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::LSR_ZERO_PAGE_X:
    {
        uint8_t address = (bus->read(PC) + X) & 0xFF;
        PC++;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::LSR_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::LSR_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }

    // ror
    case opcode::ROR_ACCUMULATOR:
    {
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (A & 0x01) != 0);
        A >>= 1;
        if (old_carry)
            A |= 0x80;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80) != 0);
        break;
    }
    case opcode::ROR_ZERO_PAGE:
    {
        uint8_t address = bus->read(PC);
        PC++;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        if (old_carry)
            value |= 0x80;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ROR_ZERO_PAGE_X:
    {
        uint8_t address = (bus->read(PC) + X) & 0xFF;
        PC++;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        if (old_carry)
            value |= 0x80;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ROR_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        if (old_carry)
            value |= 0x80;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ROR_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x01) != 0);
        value >>= 1;
        if (old_carry)
            value |= 0x80;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    // rol
    case opcode::ROL_ACCUMULATOR:
    {
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (A & 0x80) != 0);
        A <<= 1;
        if (old_carry)
            A |= 0x01;
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80) != 0);
        break;
    }
    case opcode::ROL_ZERO_PAGE:
    {
        uint8_t address = bus->read(PC);
        PC++;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        if (old_carry)
            value |= 0x01;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ROL_ZERO_PAGE_X:
    {
        uint8_t address = (bus->read(PC) + X) & 0xFF;
        PC++;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        if (old_carry)
            value |= 0x01;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }

    case opcode::ROL_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        if (old_carry)
            value |= 0x01;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::ROL_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        bool old_carry = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY, (value & 0x80) != 0);
        value <<= 1;
        if (old_carry)
            value |= 0x01;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    // inc
    case opcode::INC_ZERO_PAGE:
    {
        uint8_t address = bus->read(PC);
        PC++;
        uint8_t value = bus->read(address);
        value++;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::INC_ZERO_PAGE_X:
    {
        uint8_t address = (bus->read(PC) + X) & 0xFF;
        PC++;
        uint8_t value = bus->read(address);
        value++;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::INC_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        value++;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::INC_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        value++;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }

    // dec
    case opcode::DEC_ZERO_PAGE:
    {
        uint8_t address = bus->read(PC);
        PC++;
        uint8_t value = bus->read(address);
        value--;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::DEC_ZERO_PAGE_X:
    {
        uint8_t address = (bus->read(PC) + X) & 0xFF;
        PC++;
        uint8_t value = bus->read(address);
        value--;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::DEC_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        value--;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }
    case opcode::DEC_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        value--;
        bus->write(address, value);
        set_Flag(FLAG_ZERO, (value == 0));
        set_Flag(FLAG_NEGATIVE, (value & 0x80) != 0);
        break;
    }

    //===============================================
    //==== flag instructions ==========================
    //===============================================
    case opcode::CLC:
    {
        set_Flag(FLAG_CARRY, false);
        break;
    }
    case opcode::SEC:
    {
        set_Flag(FLAG_CARRY, true);
        break;
    }

    case opcode::CLI:
    {
        set_Flag(FLAG_INTERRUPT, false);
        break;
    }
    case opcode::SEI:
    {
        set_Flag(FLAG_INTERRUPT, true);
        break;
    }
    case opcode::CLV:
    {
        set_Flag(FLAG_OVERFLOW, false);
        break;
    }
    case opcode::CLD:
    {
        set_Flag(FLAG_DECIMAL, false);
        break;
    }
    case opcode::SED:
    {
        set_Flag(FLAG_DECIMAL, true);
        break;
    }

        //===============================================
        //============Stack Operations====================
        //===============================================

    case opcode::PHA:
    {
        push(A);
        break;
    }
    case opcode::PLA:
    {
        A = pop();
        set_Flag(FLAG_ZERO, (A == 0));
        set_Flag(FLAG_NEGATIVE, (A & 0x80));
        break;
    }
    case opcode::PHP:
    {
        push(P | FLAG_BREAK);
        break;
    }
    case opcode::PLP:
    {
        P = pop();
        break;
    }

    //===============================================
    //==jump and subroutine instructions================
    //===============================================
    case opcode::JSR:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        push((PC - 1) >> 8);
        push((PC - 1) & 0xFF);
        PC = address;
        break;
    }
    case opcode::RTS:
    {
        uint16_t return_address = pop();
        return_address |= (pop() << 8);
        PC = return_address + 1;
        break;
    }
    case opcode::JMP_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC = address;
        break;
    }
    case opcode::JMP_INDIRECT:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        uint16_t jump_address = bus->read(address) | (bus->read((address & 0xFF00) | ((address + 1) & 0x00FF)) << 8);
        PC = jump_address;
        break;
    }

    //ADC
    case opcode::ADC_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_ZERO_PAGE_X:
    {
        uint8_t value = bus->read((bus->read(PC) + X) & 0xFF);
        PC++;
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_ABSOLUTE_Y:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + Y;
        PC += 2;
        uint8_t value = bus->read(address);
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_INDIRECT_X:
    {
        uint8_t zero_page_addr = (bus->read(PC) + X) & 0xFF;
        uint16_t address = bus->read(zero_page_addr) | (bus->read((zero_page_addr + 1) & 0xFF) << 8);
        PC++;
        uint8_t value = bus->read(address);
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }
    case opcode::ADC_INDIRECT_Y:
    {
        uint8_t zero_page_addr = bus->read(PC);
        uint16_t address = (bus->read((zero_page_addr + 1) & 0xFF) << 8) | bus->read(zero_page_addr);
        address += Y;
        PC++;
        uint8_t value = bus->read(address);
        uint16_t sum = A + value + (get_Flag(FLAG_CARRY) ? 1 : 0);
        set_Flag(FLAG_CARRY, sum > 0xFF);
        set_Flag(FLAG_ZERO, (sum & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (sum & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (~(A ^ value) & (A ^ sum) & 0x80) != 0);
        A = sum & 0xFF;
        break;
    }

    //SBC
    case opcode::SBC_IMMEDIATE:
    {
        uint8_t value = bus->read(PC);
        PC++;
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }

    case opcode::SBC_ZERO_PAGE:
    {
        uint8_t value = bus->read(bus->read(PC));
        PC++;
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }
    case opcode::SBC_ZERO_PAGE_X:
    {
        uint8_t value = bus->read((bus->read(PC) + X) & 0xFF);
        PC++;
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }
    case opcode::SBC_ABSOLUTE:
    {
        uint16_t address = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint8_t value = bus->read(address);
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }
    case opcode::SBC_ABSOLUTE_X:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + X;
        PC += 2;
        uint8_t value = bus->read(address);
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }
    case opcode::SBC_ABSOLUTE_Y:
    {
        uint16_t address = (bus->read(PC) | (bus->read(PC + 1) << 8)) + Y;
        PC += 2;
        uint8_t value = bus->read(address);
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }
    case opcode::SBC_INDIRECT_X:
    {
        uint8_t zero_page_addr = (bus->read(PC) + X) & 0xFF;
        uint16_t address = bus->read(zero_page_addr) | (bus->read((zero_page_addr + 1) & 0xFF) << 8);
        PC++;
        uint8_t value = bus->read(address);
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }
    case opcode::SBC_INDIRECT_Y:
    {
        uint8_t zero_page_addr = bus->read(PC);
        uint16_t address = (bus->read((zero_page_addr + 1) & 0xFF) << 8) | bus->read(zero_page_addr);
        address += Y;
        PC++;
        uint8_t value = bus->read(address);
        uint16_t diff = A - value - (get_Flag(FLAG_CARRY) ? 0 : 1);
        set_Flag(FLAG_CARRY, diff < 0x100);
        set_Flag(FLAG_ZERO, (diff & 0xFF) == 0);
        set_Flag(FLAG_NEGATIVE, (diff & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, ((A ^ diff) & (A ^ value) & 0x80) != 0);
        A = diff & 0xFF;
        break;
    }

    //=======================
    //==== ststem instructions =======
    // =======================

    case opcode::BRK:
    {
        PC++;
        push((PC >> 8) & 0xFF);
        push(PC & 0xFF);
        push(P | FLAG_BREAK);
        set_Flag(FLAG_INTERRUPT, true);
        PC = bus->read(0xFFFE) | (bus->read(0xFFFF) << 8);
        break;
    }

    case opcode::RTI:
    {
        P = pop();
        uint16_t return_address = pop();
        return_address |= (pop() << 8);
        PC = return_address;
        break;
    }





    //===============================================
    //============Increment Decrement================
    //===============================================
    case opcode::INX:
    {
        X++;
        set_Flag(FLAG_ZERO, (X == 0));
        set_Flag(FLAG_NEGATIVE, (X & 0x80));
        break;
    }
    case opcode::INY:
    {
        Y++;
        set_Flag(FLAG_ZERO, (Y == 0));
        set_Flag(FLAG_NEGATIVE, (Y & 0x80));
        break;
    }
    case opcode::DEX:
    {
        X--;
        set_Flag(FLAG_ZERO, (X == 0));
        set_Flag(FLAG_NEGATIVE, (X & 0x80));
        break;
    }
    case opcode::DEY:
    {
        Y--;
        set_Flag(FLAG_ZERO, (Y == 0));
        set_Flag(FLAG_NEGATIVE, (Y & 0x80));
        break;
    }
    //===============================================
    //====================NOP========================
    //===============================================
    case opcode::NOP:
    {
        break;
    }

    default:
    {
        break;
    }
    }
}

void cpu6502::run()
{
    while (true)
    {
        fetch();
        decode();
        execute();
    }
}