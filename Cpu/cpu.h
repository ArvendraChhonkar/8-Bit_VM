#ifndef CPU_H
#define CPU_H

#include "../bus.h"
#include <stdint.h>
class Bus; // Forward declaration of the Bus class

enum class opcode : uint8_t
{
    // --- Load Accumulator (LDA) ---
    LDA_IMMEDIATE = 0xA9,
    LDA_ZERO_PAGE = 0xA5,
    LDA_ZERO_PAGE_X = 0xB5,
    LDA_ABSOLUTE = 0xAD,
    LDA_ABSOLUTE_X = 0xBD,
    LDA_ABSOLUTE_Y = 0xB9,
    LDA_INDIRECT_X = 0xA1,
    LDA_INDIRECT_Y = 0xB1,

    // --- Load X Register (LDX) ---
    LDX_IMMEDIATE = 0xA2,
    LDX_ZERO_PAGE = 0xA6,
    LDX_ZERO_PAGE_Y = 0xB6,
    LDX_ABSOLUTE = 0xAE,
    LDX_ABSOLUTE_Y = 0xBE,

    // --- Load Y Register (LDY) ---
    LDY_IMMEDIATE = 0xA0,
    LDY_ZERO_PAGE = 0xA4,
    LDY_ZERO_PAGE_X = 0xB4,
    LDY_ABSOLUTE = 0xAC,
    LDY_ABSOLUTE_X = 0xBC,

    // --- Store Accumulator (STA) ---
    STA_ZERO_PAGE = 0x85,
    STA_ZERO_PAGE_X = 0x95,
    STA_ABSOLUTE = 0x8D,
    STA_ABSOLUTE_X = 0x9D,
    STA_ABSOLUTE_Y = 0x99,
    STA_INDIRECT_X = 0x81,
    STA_INDIRECT_Y = 0x91,

    // --- Store X Register (STX) ---
    STX_ZERO_PAGE = 0x86,
    STX_ZERO_PAGE_Y = 0x96,
    STX_ABSOLUTE = 0x8E,

    // --- Store Y Register (STY) ---
    STY_ZERO_PAGE = 0x84,
    STY_ZERO_PAGE_X = 0x94,
    STY_ABSOLUTE = 0x8C,

    // --- Transfer Instructions ---
    TAX = 0xAA, // Transfer Accumulator to X
    TAY = 0xA8, // Transfer Accumulator to Y
    TXA = 0x8A, // Transfer X to Accumulator
    TYA = 0x98, // Transfer Y to Accumulator
    TSX = 0x9A, // Transfer Stack Pointer to X
    TXS = 0xBA, // Transfer X to Stack Pointer

    //----Increment/Decrement Instructions---
    INX = 0xE8, // Increment X Register
    INY = 0xC8, // Increment Y Register
    DEX = 0xCA, // Decrement X Register
    DEY = 0x88, // Decrement Y Register

    // --- Arithmetic Instructions ---
    // Add with Carry (ADC)
    ADC_IMMEDIATE = 0x69,   // Add with Carry (Immediate)
    ADC_ZERO_PAGE = 0x65,   // Add with Carry (Zero Page)
    ADC_ZERO_PAGE_X = 0x75, // Add with Carry (Zero Page,X)
    ADC_ABSOLUTE = 0x6D,    // Add with Carry (Absolute
    ADC_ABSOLUTE_X = 0x7D,  // Add with Carry (Absolute,X)
    ADC_ABSOLUTE_Y = 0x79,  // Add with Carry (Absolute,Y)
    ADC_INDIRECT_X = 0x61,  // Add with Carry (Indirect,X)
    ADC_INDIRECT_Y = 0x71,  // Add with Carry (Indirect,Y)
    // Subtract with Carry (SBC)
    SBC_IMMEDIATE = 0xE9,   // Subtract with Carry (Immediate)
    SBC_ZERO_PAGE = 0xE5,   // Subtract with Carry (Zero Page)
    SBC_ZERO_PAGE_X = 0xF5, // Subtract with Carry (Zero Page,X)
    SBC_ABSOLUTE = 0xED,    // Subtract with Carry (Absolute)
    SBC_ABSOLUTE_X = 0xFD,  // Subtract with Carry (
    SBC_ABSOLUTE_Y = 0xF9,  // Subtract with Carry (Absolute,Y)
    SBC_INDIRECT_X = 0xE1,  // Subtract with Carry (
    SBC_INDIRECT_Y = 0xF1,  // Subtract with Carry (Indirect,Y)
    // compare instructions (CMP)
    CMP_IMMEDIATE = 0xC9,   // Compare (Immediate)
    CMP_ZERO_PAGE = 0xC5,   // Compare (Zero Page)
    CMP_ZERO_PAGE_X = 0xD5, // Compare (Zero Page,X)
    CMP_ABSOLUTE = 0xCD,    // Compare (Absolute)
    CMP_ABSOLUTE_X = 0xDD,  // Compare (Absolute,X)
    CMP_ABSOLUTE_Y = 0xD9,  // Compare (Absolute,Y)
    CMP_INDIRECT_X = 0xC1,  // Compare (Indirect,X)
    CMP_INDIRECT_Y = 0xD1,  // Compare (Indirect,Y)
    // compare instructions (CPX)
    CPX_IMMEDIATE = 0xE0, // Compare X Register (Immediate)
    CPX_ZERO_PAGE = 0xE4, // Compare X Register (Zero Page)
    CPX_ABSOLUTE = 0xEC,  // Compare X Register (Absolute
    // compare instructions (CPY)
    CPY_IMMEDIATE = 0xC0, // Compare Y Register (Immediate)
    CPY_ZERO_PAGE = 0xC4, // Compare Y Register (Zero
    CPY_ABSOLUTE = 0xCC,  // Compare Y Register (Absolute)

    //--Logical Instructions---
    // AND
    AND_IMMEDIATE = 0x29,   // AND (Immediate)
    AND_ZERO_PAGE = 0x25,   // AND (Zero Page)
    AND_ZERO_PAGE_X = 0x35, // AND (Zero Page,X)
    AND_ABSOLUTE = 0x2D,    // AND (Absolute)
    AND_ABSOLUTE_X = 0x3D,  // AND (Absolute,X)
    AND_ABSOLUTE_Y = 0x39,  // AND (Absolute,Y)
    AND_INDIRECT_X = 0x21,  // AND (Indirect,X)
    AND_INDIRECT_Y = 0x31,  // AND (Indirect,Y)
    // OR
    ORA_IMMEDIATE = 0x09,   // ORA (Immediate)
    ORA_ZERO_PAGE = 0x05,   // ORA (Zero Page)
    ORA_ZERO_PAGE_X = 0x15, // ORA (Zero Page,X)
    ORA_ABSOLUTE = 0x0D,    // ORA (Absolute
    ORA_ABSOLUTE_X = 0x1D,  // ORA (Absolute,X)
    ORA_ABSOLUTE_Y = 0x19,  // ORA (Absolute
    ORA_INDIRECT_X = 0x01,  // ORA (Indirect,X)
    ORA_INDIRECT_Y = 0x11,  // ORA (Indirect,Y
    // EOR Rxclusive OR
    EOR_IMMEDIATE = 0x49,   // EOR (Immediate)
    EOR_ZERO_PAGE = 0x45,   // EOR (Zero Page)
    EOR_ZERO_PAGE_X = 0x55, // EOR (Zero Page,X)
    EOR_ABSOLUTE = 0x4D,    // EOR (Absolute)
    EOR_ABSOLUTE_X = 0x5D,  // EOR (Absolute,X)
    EOR_ABSOLUTE_Y = 0x59,  // EOR (Absolute
    EOR_INDIRECT_X = 0x41,  // EOR (Indirect,X)
    EOR_INDIRECT_Y = 0x51,  // EOR (Indirect,Y

    // Bit Test (BIT)
    BIT_ZERO_PAGE = 0x24, // BIT (Zero Page)
    BIT_ABSOLUTE = 0x2C,  // BIT (Absolute)

    // ---Shift / Rotate Instructions---
    // ASL (Arithmetic Shift Left)
    ASL_ACCUMULATOR = 0x0A, // ASL (Accumulator)
    ASL_ZERO_PAGE = 0x06,   // ASL (Zero Page)
    ASL_ZERO_PAGE_X = 0x16, // ASL (Zero Page,X)
    ASL_ABSOLUTE = 0x0E,    // ASL (Absolute)
    ASL_ABSOLUTE_X = 0x1E,  // ASL (Absolute,X)
    // LSR (Logical Shift Right)
    LSR_ACCUMULATOR = 0x4A, // LSR (Accumulator)
    LSR_ZERO_PAGE = 0x46,   // LSR (Zero Page)
    LSR_ZERO_PAGE_X = 0x56, // LSR (Zero Page,X)
    LSR_ABSOLUTE = 0x4E,    // LSR (Absolute)
    LSR_ABSOLUTE_X = 0x5E,  // LSR (Absolute,X)
    // ROL (Rotate Left)
    ROL_ACCUMULATOR = 0x2A, // ROL (Accumulator)
    ROL_ZERO_PAGE = 0x26,   // ROL (Zero Page)
    ROL_ZERO_PAGE_X = 0x36, // ROL (Zero Page,X)
    ROL_ABSOLUTE = 0x2E,    // ROL (Absolute)
    ROL_ABSOLUTE_X = 0x3E,  // ROL (Absolute,X)
    // ROR (Rotate Right)
    ROR_ACCUMULATOR = 0x6A, // ROR (Accumulator)
    ROR_ZERO_PAGE = 0x66,   // ROR (Zero Page)
    ROR_ZERO_PAGE_X = 0x76, // ROR (Zero Page,X)
    ROR_ABSOLUTE = 0x6E,    // ROR (Absolute)
    ROR_ABSOLUTE_X = 0x7E,  // ROR (Absolute,X)

    // Increment Memory (INC)
    INC_ZERO_PAGE = 0xE6,   // INC (Zero Page)
    INC_ZERO_PAGE_X = 0xF6, // INC (Zero Page,X)
    INC_ABSOLUTE = 0xEE,    // INC (Absolute)
    INC_ABSOLUTE_X = 0xFE,  // INC (Absolute,X)

    // Decrement Memory (DEC)
    DEC_ZERO_PAGE = 0xC6,   // DEC (Zero Page)
    DEC_ZERO_PAGE_X = 0xD6, // DEC (Zero Page,X)
    DEC_ABSOLUTE = 0xCE,    // DEC (Absolute)
    DEC_ABSOLUTE_X = 0xDE,  // DEC (Absolute,X)

    //--- Branch Instructions ---
    // BPL (Branch if Plus)
    BPL = 0x10, // Branch if Plus
    // BMI (Branch if Minus)
    BMI = 0x30, // Branch if Minus
    // BVC (Branch if Overflow Clear)
    BVC = 0x50, // Branch if Overflow Clear
    // BVS (Branch if Overflow Set)
    BVS = 0x70, // Branch if Overflow Set
    // BCC (Branch if Carry Clear)
    BCC = 0x90, // Branch if Carry Clear
    // BCS (Branch if Carry Set)
    BCS = 0xB0, // Branch if Carry Set
    // BEQ (Branch if Equal)
    BEQ = 0xF0, // Branch if Equal
    // BNE (Branch if Not Equal)
    BNE = 0xD0, // Branch if Not Equal

    //--- Jump Instructions ---
    JMP_ABSOLUTE = 0x4C, // Jump to Address (Absolute)
    JMP_INDIRECT = 0x6C, // Jump to Address (Indirect)

    JSR = 0x20, // Jump to Subroutine
    RTS = 0x60, // Return from Subroutine

    // Stack Instructions
    PHA = 0x48, // Push Accumulator onto Stack
    PLA = 0x68, // Pull Accumulator from Stack
    PHP = 0x08, // Push Processor Status onto Stack
    PLP = 0x28, // Pull Processor Status from Stack

    // --- Flag Instructions ---
    CLC = 0x18, // Clear Carry Flag
    SEC = 0x38, // Set Carry Flag
    CLI = 0x58, // Clear Interrupt Disable Flag
    SEI = 0x78, // Set Interrupt Disable Flag
    CLV = 0xB8, // Clear Overflow Flag
    CLD = 0xD8, // Clear Decimal Mode Flag
    SED = 0xF8, // Set Decimal Mode Flag

    // --- System Instructions ---
    BRK = 0x00, // Force Interrupt
    RTI = 0x40, // Return from Interrupt
    NOP = 0xEA, // No Operation
};

class cpu6502
{
public:
    cpu6502(Bus *bus);
    void reset();
    void fetch();
    void decode();
    void execute();
    void run();
    // Status Register Flags (bit positions in P)
    static constexpr uint8_t FLAG_CARRY = 0x01;     // Bit 0
    static constexpr uint8_t FLAG_ZERO = 0x02;      // Bit 1
    static constexpr uint8_t FLAG_INTERRUPT = 0x04; // Bit 2
    static constexpr uint8_t FLAG_DECIMAL = 0x08;   // Bit 3
    static constexpr uint8_t FLAG_BREAK = 0x10;     // Bit 4
    static constexpr uint8_t FLAG_UNUSED = 0x20;    // Bit 5 (always set to 1 in hardware)
    uint8_t FLAG_OVERFLOW = 0x40;                   // Bit 6
    uint8_t FLAG_NEGATIVE = 0x80;                   // Bit 7

    // temprarely not private ;

    uint8_t A, X, Y; // Accumulator, X and Y registers
    uint8_t SP, P;   // Stack Pointer and Processor Status Register
    uint16_t PC;     // Program Counter

    opcode currentOpcode; // Current opcode being executed

private:
    uint8_t fetched_opcode;
    uint16_t temp_address;
    Bus *bus; // Pointer to the Bus class

    void push(uint8_t value)
    {
        bus->write(0x0100 | SP, value);
        SP--;
    }
    uint8_t pop()
    {
        SP++;
        return bus->read(0x0100 | SP);
    }
    // P registor
    // uint8_t readPC();

    void set_Flag(uint8_t flag, bool value); // checks if the conditon is true or false and sets the flag accordingly
    bool get_Flag(uint8_t flag);
};

#endif