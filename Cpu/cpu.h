#ifndef CPU_H
#define CPU_H

#include "../bus.h"
#include <stdint.h>

class Bus;

enum class opcode : uint8_t {
    // --- Load Accumulator (LDA) ---
    LDA_IMMEDIATE   = 0xA9,
    LDA_ZERO_PAGE   = 0xA5,
    LDA_ZERO_PAGE_X = 0xB5,
    LDA_ABSOLUTE    = 0xAD,
    LDA_ABSOLUTE_X  = 0xBD,
    LDA_ABSOLUTE_Y  = 0xB9,
    LDA_INDIRECT_X  = 0xA1,
    LDA_INDIRECT_Y  = 0xB1,

    // --- Load X Register (LDX) ---
    LDX_IMMEDIATE   = 0xA2,
    LDX_ZERO_PAGE   = 0xA6,
    LDX_ZERO_PAGE_Y = 0xB6,
    LDX_ABSOLUTE    = 0xAE,
    LDX_ABSOLUTE_Y  = 0xBE,

    // --- Load Y Register (LDY) ---
    LDY_IMMEDIATE   = 0xA0,
    LDY_ZERO_PAGE   = 0xA4,
    LDY_ZERO_PAGE_X = 0xB4,
    LDY_ABSOLUTE    = 0xAC,
    LDY_ABSOLUTE_X  = 0xBC,

    // --- Store Accumulator (STA) ---
    STA_ZERO_PAGE   = 0x85,
    STA_ZERO_PAGE_X = 0x95,
    STA_ABSOLUTE    = 0x8D,
    STA_ABSOLUTE_X  = 0x9D,
    STA_ABSOLUTE_Y  = 0x99,
    STA_INDIRECT_X  = 0x81,
    STA_INDIRECT_Y  = 0x91,

    // --- Store X Register (STX) ---
    STX_ZERO_PAGE   = 0x86,
    STX_ZERO_PAGE_Y = 0x96,
    STX_ABSOLUTE    = 0x8E,

    // --- Store Y Register (STY) ---
    STY_ZERO_PAGE   = 0x84,
    STY_ZERO_PAGE_X = 0x94,
    STY_ABSOLUTE    = 0x8C,

    // --- Transfer Instructions ---
    TAX = 0xAA,
    TAY = 0xA8,
    TXA = 0x8A,
    TYA = 0x98,
    TSX = 0x9A,
    TXS = 0xBA,

    // --- Increment / Decrement ---
    INX = 0xE8,
    INY = 0xC8,
    DEX = 0xCA,
    DEY = 0x88,

    // --- ADC ---
    ADC_IMMEDIATE   = 0x69,
    ADC_ZERO_PAGE   = 0x65,
    ADC_ZERO_PAGE_X = 0x75,
    ADC_ABSOLUTE    = 0x6D,
    ADC_ABSOLUTE_X  = 0x7D,
    ADC_ABSOLUTE_Y  = 0x79,
    ADC_INDIRECT_X  = 0x61,
    ADC_INDIRECT_Y  = 0x71,

    // --- SBC ---
    SBC_IMMEDIATE   = 0xE9,
    SBC_ZERO_PAGE   = 0xE5,
    SBC_ZERO_PAGE_X = 0xF5,
    SBC_ABSOLUTE    = 0xED,
    SBC_ABSOLUTE_X  = 0xFD,
    SBC_ABSOLUTE_Y  = 0xF9,
    SBC_INDIRECT_X  = 0xE1,
    SBC_INDIRECT_Y  = 0xF1,

    // --- CMP ---
    CMP_IMMEDIATE   = 0xC9,
    CMP_ZERO_PAGE   = 0xC5,
    CMP_ZERO_PAGE_X = 0xD5,
    CMP_ABSOLUTE    = 0xCD,
    CMP_ABSOLUTE_X  = 0xDD,
    CMP_ABSOLUTE_Y  = 0xD9,
    CMP_INDIRECT_X  = 0xC1,
    CMP_INDIRECT_Y  = 0xD1,

    // --- CPX ---
    CPX_IMMEDIATE   = 0xE0,
    CPX_ZERO_PAGE   = 0xE4,
    CPX_ABSOLUTE    = 0xEC,

    // --- CPY ---
    CPY_IMMEDIATE   = 0xC0,
    CPY_ZERO_PAGE   = 0xC4,
    CPY_ABSOLUTE    = 0xCC,

    // --- AND ---
    AND_IMMEDIATE   = 0x29,
    AND_ZERO_PAGE   = 0x25,
    AND_ZERO_PAGE_X = 0x35,
    AND_ABSOLUTE    = 0x2D,
    AND_ABSOLUTE_X  = 0x3D,
    AND_ABSOLUTE_Y  = 0x39,
    AND_INDIRECT_X  = 0x21,
    AND_INDIRECT_Y  = 0x31,

    // --- ORA ---
    ORA_IMMEDIATE   = 0x09,
    ORA_ZERO_PAGE   = 0x05,
    ORA_ZERO_PAGE_X = 0x15,
    ORA_ABSOLUTE    = 0x0D,
    ORA_ABSOLUTE_X  = 0x1D,
    ORA_ABSOLUTE_Y  = 0x19,
    ORA_INDIRECT_X  = 0x01,
    ORA_INDIRECT_Y  = 0x11,

    // --- EOR ---
    EOR_IMMEDIATE   = 0x49,
    EOR_ZERO_PAGE   = 0x45,
    EOR_ZERO_PAGE_X = 0x55,
    EOR_ABSOLUTE    = 0x4D,
    EOR_ABSOLUTE_X  = 0x5D,
    EOR_ABSOLUTE_Y  = 0x59,
    EOR_INDIRECT_X  = 0x41,
    EOR_INDIRECT_Y  = 0x51,

    // --- BIT ---
    BIT_ZERO_PAGE   = 0x24,
    BIT_ABSOLUTE    = 0x2C,

    // --- ASL ---
    ASL_ACCUMULATOR = 0x0A,
    ASL_ZERO_PAGE   = 0x06,
    ASL_ZERO_PAGE_X = 0x16,
    ASL_ABSOLUTE    = 0x0E,
    ASL_ABSOLUTE_X  = 0x1E,

    // --- LSR ---
    LSR_ACCUMULATOR = 0x4A,
    LSR_ZERO_PAGE   = 0x46,
    LSR_ZERO_PAGE_X = 0x56,
    LSR_ABSOLUTE    = 0x4E,
    LSR_ABSOLUTE_X  = 0x5E,

    // --- ROL ---
    ROL_ACCUMULATOR = 0x2A,
    ROL_ZERO_PAGE   = 0x26,
    ROL_ZERO_PAGE_X = 0x36,
    ROL_ABSOLUTE    = 0x2E,
    ROL_ABSOLUTE_X  = 0x3E,

    // --- ROR ---
    ROR_ACCUMULATOR = 0x6A,
    ROR_ZERO_PAGE   = 0x66,
    ROR_ZERO_PAGE_X = 0x76,
    ROR_ABSOLUTE    = 0x6E,
    ROR_ABSOLUTE_X  = 0x7E,

    // --- INC (memory) ---
    INC_ZERO_PAGE   = 0xE6,
    INC_ZERO_PAGE_X = 0xF6,
    INC_ABSOLUTE    = 0xEE,
    INC_ABSOLUTE_X  = 0xFE,

    // --- DEC (memory) ---
    DEC_ZERO_PAGE   = 0xC6,
    DEC_ZERO_PAGE_X = 0xD6,
    DEC_ABSOLUTE    = 0xCE,
    DEC_ABSOLUTE_X  = 0xDE,

    // --- Branches ---
    BPL = 0x10,
    BMI = 0x30,
    BVC = 0x50,
    BVS = 0x70,
    BCC = 0x90,
    BCS = 0xB0,
    BEQ = 0xF0,
    BNE = 0xD0,

    // --- Jumps ---
    JMP_ABSOLUTE = 0x4C,
    JMP_INDIRECT = 0x6C,
    JSR = 0x20,
    RTS = 0x60,

    // --- Stack ---
    PHA = 0x48,
    PLA = 0x68,
    PHP = 0x08,
    PLP = 0x28,

    // --- Flags ---
    CLC = 0x18,
    SEC = 0x38,
    CLI = 0x58,
    SEI = 0x78,
    CLV = 0xB8,
    CLD = 0xD8,
    SED = 0xF8,

    // --- System ---
    BRK = 0x00,
    RTI = 0x40,
    NOP = 0xEA,
};

class cpu6502 {
public:
    cpu6502(Bus* bus);
    void reset();
    void fetch();
    void decode();
    void execute();
    void run();

    // Flag masks
    uint8_t FLAG_CARRY     = 0x01;
    uint8_t FLAG_ZERO      = 0x02;
    uint8_t FLAG_INTERRUPT = 0x04;
    uint8_t FLAG_DECIMAL   = 0x08;
    uint8_t FLAG_BREAK     = 0x10;
    uint8_t FLAG_UNUSED    = 0x20;
    uint8_t FLAG_OVERFLOW  = 0x40;
    uint8_t FLAG_NEGATIVE  = 0x80;

    //to close/stop the execution
    bool halted = false;

    // Registers
    uint8_t A, X, Y;
    uint8_t SP, P;
    uint16_t PC;

    opcode currentOpcode;

    // Public read accessor for tests
    bool get_Flag(uint8_t flag);

private:
    uint8_t fetched_opcode;
    Bus* bus;

    void set_Flag(uint8_t flag, bool value);

    // ---- Stack primitives ----
    void push(uint8_t v) { bus->write(0x0100 | SP, v); SP--; }
    uint8_t pop()        { SP++; return bus->read(0x0100 | SP); }

    // ---- Address helpers ----
    uint16_t addr_zp()   { return bus->read(PC++); }
    uint16_t addr_zpx()  { return (bus->read(PC++) + X) & 0xFF; }
    uint16_t addr_zpy()  { return (bus->read(PC++) + Y) & 0xFF; }
    uint16_t addr_abs()  {
        uint16_t a = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        return a;
    }
    uint16_t addr_absx() { return addr_abs() + X; }
    uint16_t addr_absy() { return addr_abs() + Y; }
    uint16_t addr_indx() {
        uint8_t zp = (bus->read(PC++) + X) & 0xFF;
        return bus->read(zp) | (bus->read((zp + 1) & 0xFF) << 8);
    }
    uint16_t addr_indy() {
        uint8_t zp = bus->read(PC++);
        return ((bus->read((zp + 1) & 0xFF) << 8) | bus->read(zp)) + Y;
    }

    // ---- Operand fetch (address → value) ----
    uint8_t fetch_imm()  { return bus->read(PC++); }
    uint8_t fetch_zp()   { return bus->read(addr_zp()); }
    uint8_t fetch_zpx()  { return bus->read(addr_zpx()); }
    uint8_t fetch_zpy()  { return bus->read(addr_zpy()); }
    uint8_t fetch_abs()  { return bus->read(addr_abs()); }
    uint8_t fetch_absx() { return bus->read(addr_absx()); }
    uint8_t fetch_absy() { return bus->read(addr_absy()); }
    uint8_t fetch_indx() { return bus->read(addr_indx()); }
    uint8_t fetch_indy() { return bus->read(addr_indy()); }

    // ---- Operation helpers ----
    void do_lda(uint8_t v) { A = v; set_Flag(FLAG_ZERO, A == 0); set_Flag(FLAG_NEGATIVE, A & 0x80); }
    void do_ldx(uint8_t v) { X = v; set_Flag(FLAG_ZERO, X == 0); set_Flag(FLAG_NEGATIVE, X & 0x80); }
    void do_ldy(uint8_t v) { Y = v; set_Flag(FLAG_ZERO, Y == 0); set_Flag(FLAG_NEGATIVE, Y & 0x80); }

    void do_and(uint8_t v) { A &= v; set_Flag(FLAG_ZERO, A == 0); set_Flag(FLAG_NEGATIVE, A & 0x80); }
    void do_ora(uint8_t v) { A |= v; set_Flag(FLAG_ZERO, A == 0); set_Flag(FLAG_NEGATIVE, A & 0x80); }
    void do_eor(uint8_t v) { A ^= v; set_Flag(FLAG_ZERO, A == 0); set_Flag(FLAG_NEGATIVE, A & 0x80); }

    void do_cmp(uint8_t v) {
        set_Flag(FLAG_CARRY,    A >= v);
        set_Flag(FLAG_ZERO,     A == v);
        set_Flag(FLAG_NEGATIVE, (uint8_t)(A - v) & 0x80);
    }
    void do_cpx(uint8_t v) {
        set_Flag(FLAG_CARRY,    X >= v);
        set_Flag(FLAG_ZERO,     X == v);
        set_Flag(FLAG_NEGATIVE, (uint8_t)(X - v) & 0x80);
    }
    void do_cpy(uint8_t v) {
        set_Flag(FLAG_CARRY,    Y >= v);
        set_Flag(FLAG_ZERO,     Y == v);
        set_Flag(FLAG_NEGATIVE, (uint8_t)(Y - v) & 0x80);
    }

    void do_bit(uint8_t v) {
        set_Flag(FLAG_ZERO,     (A & v) == 0);
        set_Flag(FLAG_NEGATIVE, (v & 0x80) != 0);
        set_Flag(FLAG_OVERFLOW, (v & 0x40) != 0);
    }

    void do_adc(uint8_t v) {
        uint16_t sum = A + v + (get_Flag(FLAG_CARRY) ? 1 : 0);
        uint8_t result = (uint8_t)sum;
        set_Flag(FLAG_CARRY,    sum > 0xFF);
        set_Flag(FLAG_ZERO,     result == 0);
        set_Flag(FLAG_NEGATIVE, result & 0x80);
        set_Flag(FLAG_OVERFLOW, (~(A ^ v) & (A ^ result) & 0x80) != 0);
        A = result;
    }
    void do_sbc(uint8_t v) {
        int16_t diff = (int16_t)A - (int16_t)v - (get_Flag(FLAG_CARRY) ? 0 : 1);
        uint8_t result = (uint8_t)diff;
        set_Flag(FLAG_CARRY,    diff >= 0);
        set_Flag(FLAG_ZERO,     result == 0);
        set_Flag(FLAG_NEGATIVE, result & 0x80);
        set_Flag(FLAG_OVERFLOW, ((A ^ v) & (A ^ result) & 0x80) != 0);
        A = result;
    }

    void do_inc_mem(uint16_t addr) {
        uint8_t v = bus->read(addr) + 1;
        bus->write(addr, v);
        set_Flag(FLAG_ZERO,     v == 0);
        set_Flag(FLAG_NEGATIVE, v & 0x80);
    }
    void do_dec_mem(uint16_t addr) {
        uint8_t v = bus->read(addr) - 1;
        bus->write(addr, v);
        set_Flag(FLAG_ZERO,     v == 0);
        set_Flag(FLAG_NEGATIVE, v & 0x80);
    }

    void do_asl_acc() {
        set_Flag(FLAG_CARRY,    A & 0x80);
        A <<= 1;
        set_Flag(FLAG_ZERO,     A == 0);
        set_Flag(FLAG_NEGATIVE, A & 0x80);
    }
    void do_asl_mem(uint16_t addr) {
        uint8_t v = bus->read(addr);
        set_Flag(FLAG_CARRY,    v & 0x80);
        v <<= 1;
        bus->write(addr, v);
        set_Flag(FLAG_ZERO,     v == 0);
        set_Flag(FLAG_NEGATIVE, v & 0x80);
    }
    void do_lsr_acc() {
        set_Flag(FLAG_CARRY,    A & 0x01);
        A >>= 1;
        set_Flag(FLAG_ZERO,     A == 0);
        set_Flag(FLAG_NEGATIVE, A & 0x80);
    }
    void do_lsr_mem(uint16_t addr) {
        uint8_t v = bus->read(addr);
        set_Flag(FLAG_CARRY,    v & 0x01);
        v >>= 1;
        bus->write(addr, v);
        set_Flag(FLAG_ZERO,     v == 0);
        set_Flag(FLAG_NEGATIVE, v & 0x80);
    }
    void do_rol_acc() {
        bool old_c = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY,    A & 0x80);
        A <<= 1;
        if (old_c) A |= 0x01;
        set_Flag(FLAG_ZERO,     A == 0);
        set_Flag(FLAG_NEGATIVE, A & 0x80);
    }
    void do_rol_mem(uint16_t addr) {
        uint8_t v = bus->read(addr);
        bool old_c = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY,    v & 0x80);
        v <<= 1;
        if (old_c) v |= 0x01;
        bus->write(addr, v);
        set_Flag(FLAG_ZERO,     v == 0);
        set_Flag(FLAG_NEGATIVE, v & 0x80);
    }
    void do_ror_acc() {
        bool old_c = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY,    A & 0x01);
        A >>= 1;
        if (old_c) A |= 0x80;
        set_Flag(FLAG_ZERO,     A == 0);
        set_Flag(FLAG_NEGATIVE, A & 0x80);
    }
    void do_ror_mem(uint16_t addr) {
        uint8_t v = bus->read(addr);
        bool old_c = get_Flag(FLAG_CARRY);
        set_Flag(FLAG_CARRY,    v & 0x01);
        v >>= 1;
        if (old_c) v |= 0x80;
        bus->write(addr, v);
        set_Flag(FLAG_ZERO,     v == 0);
        set_Flag(FLAG_NEGATIVE, v & 0x80);
    }

    void branch(bool cond) {
        int8_t off = (int8_t)bus->read(PC++);
        if (cond) PC += off;
    }
};

#endif // CPU_H