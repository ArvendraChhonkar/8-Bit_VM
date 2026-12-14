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
        P |= flag;
    else
        P &= ~flag;
}

bool cpu6502::get_Flag(uint8_t flag)
{
    return (P & flag) != 0;
}

void cpu6502::reset()
{
    A = 0x0;
    X = 0x0;
    Y = 0x0;

    SP = 0xFD;
    P = 0x24;
    halted = false;
    PC = bus->read(0xFFFC) | (bus->read(0xFFFD) << 8);
}

void cpu6502::fetch()
{
    fetched_opcode = bus->read(PC);
    PC++;
}

void cpu6502::decode()
{
    currentOpcode = static_cast<opcode>(fetched_opcode);
}

void cpu6502::execute()
{
    switch (currentOpcode) {

    // ==================== LDA ====================
    case opcode::LDA_IMMEDIATE:   do_lda(fetch_imm());  break;
    case opcode::LDA_ZERO_PAGE:   do_lda(fetch_zp());   break;
    case opcode::LDA_ZERO_PAGE_X: do_lda(fetch_zpx());  break;
    case opcode::LDA_ABSOLUTE:    do_lda(fetch_abs());  break;
    case opcode::LDA_ABSOLUTE_X:  do_lda(fetch_absx()); break;
    case opcode::LDA_ABSOLUTE_Y:  do_lda(fetch_absy()); break;
    case opcode::LDA_INDIRECT_X:  do_lda(fetch_indx()); break;
    case opcode::LDA_INDIRECT_Y:  do_lda(fetch_indy()); break;

    // ==================== LDX ====================
    case opcode::LDX_IMMEDIATE:   do_ldx(fetch_imm());  break;
    case opcode::LDX_ZERO_PAGE:   do_ldx(fetch_zp());   break;
    case opcode::LDX_ZERO_PAGE_Y: do_ldx(fetch_zpy());  break;
    case opcode::LDX_ABSOLUTE:    do_ldx(fetch_abs());  break;
    case opcode::LDX_ABSOLUTE_Y:  do_ldx(fetch_absy()); break;

    // ==================== LDY ====================
    case opcode::LDY_IMMEDIATE:   do_ldy(fetch_imm());  break;
    case opcode::LDY_ZERO_PAGE:   do_ldy(fetch_zp());   break;
    case opcode::LDY_ZERO_PAGE_X: do_ldy(fetch_zpx());  break;
    case opcode::LDY_ABSOLUTE:    do_ldy(fetch_abs());  break;
    case opcode::LDY_ABSOLUTE_X:  do_ldy(fetch_absx()); break;

    // ==================== STA ====================
    case opcode::STA_ZERO_PAGE:   bus->write(addr_zp(),   A); break;
    case opcode::STA_ZERO_PAGE_X: bus->write(addr_zpx(),  A); break;
    case opcode::STA_ABSOLUTE:    bus->write(addr_abs(),  A); break;
    case opcode::STA_ABSOLUTE_X:  bus->write(addr_absx(), A); break;
    case opcode::STA_ABSOLUTE_Y:  bus->write(addr_absy(), A); break;
    case opcode::STA_INDIRECT_X:  bus->write(addr_indx(), A); break;
    case opcode::STA_INDIRECT_Y:  bus->write(addr_indy(), A); break;

    // ==================== STX ====================
    case opcode::STX_ZERO_PAGE:   bus->write(addr_zp(),  X); break;
    case opcode::STX_ZERO_PAGE_Y: bus->write(addr_zpy(), X); break;
    case opcode::STX_ABSOLUTE:    bus->write(addr_abs(), X); break;

    // ==================== STY ====================
    case opcode::STY_ZERO_PAGE:   bus->write(addr_zp(),  Y); break;
    case opcode::STY_ZERO_PAGE_X: bus->write(addr_zpx(), Y); break;
    case opcode::STY_ABSOLUTE:    bus->write(addr_abs(), Y); break;

    // ==================== Transfers ====================
    case opcode::TAX: X = A; set_Flag(FLAG_ZERO, X == 0); set_Flag(FLAG_NEGATIVE, X & 0x80); break;
    case opcode::TAY: Y = A; set_Flag(FLAG_ZERO, Y == 0); set_Flag(FLAG_NEGATIVE, Y & 0x80); break;
    case opcode::TXA: do_lda(X); break;
    case opcode::TYA: do_lda(Y); break;
    case opcode::TSX: X = SP; set_Flag(FLAG_ZERO, X == 0); set_Flag(FLAG_NEGATIVE, X & 0x80); break;
    case opcode::TXS: SP = X; break;

    // ==================== Inc/Dec registers ====================
    case opcode::INX: X++; set_Flag(FLAG_ZERO, X == 0); set_Flag(FLAG_NEGATIVE, X & 0x80); break;
    case opcode::INY: Y++; set_Flag(FLAG_ZERO, Y == 0); set_Flag(FLAG_NEGATIVE, Y & 0x80); break;
    case opcode::DEX: X--; set_Flag(FLAG_ZERO, X == 0); set_Flag(FLAG_NEGATIVE, X & 0x80); break;
    case opcode::DEY: Y--; set_Flag(FLAG_ZERO, Y == 0); set_Flag(FLAG_NEGATIVE, Y & 0x80); break;

    // ==================== CMP ====================
    case opcode::CMP_IMMEDIATE:   do_cmp(fetch_imm());  break;
    case opcode::CMP_ZERO_PAGE:   do_cmp(fetch_zp());   break;
    case opcode::CMP_ZERO_PAGE_X: do_cmp(fetch_zpx());  break;
    case opcode::CMP_ABSOLUTE:    do_cmp(fetch_abs());  break;
    case opcode::CMP_ABSOLUTE_X:  do_cmp(fetch_absx()); break;
    case opcode::CMP_ABSOLUTE_Y:  do_cmp(fetch_absy()); break;
    case opcode::CMP_INDIRECT_X:  do_cmp(fetch_indx()); break;
    case opcode::CMP_INDIRECT_Y:  do_cmp(fetch_indy()); break;

    // ==================== CPX ====================
    case opcode::CPX_IMMEDIATE: do_cpx(fetch_imm()); break;
    case opcode::CPX_ZERO_PAGE: do_cpx(fetch_zp());  break;
    case opcode::CPX_ABSOLUTE:  do_cpx(fetch_abs()); break;

    // ==================== CPY ====================
    case opcode::CPY_IMMEDIATE: do_cpy(fetch_imm()); break;
    case opcode::CPY_ZERO_PAGE: do_cpy(fetch_zp());  break;
    case opcode::CPY_ABSOLUTE:  do_cpy(fetch_abs()); break;

    // ==================== Branches ====================
    case opcode::BPL: branch(!get_Flag(FLAG_NEGATIVE)); break;
    case opcode::BMI: branch( get_Flag(FLAG_NEGATIVE)); break;
    case opcode::BVC: branch(!get_Flag(FLAG_OVERFLOW)); break;
    case opcode::BVS: branch( get_Flag(FLAG_OVERFLOW)); break;
    case opcode::BCC: branch(!get_Flag(FLAG_CARRY));    break;
    case opcode::BCS: branch( get_Flag(FLAG_CARRY));    break;
    case opcode::BEQ: branch( get_Flag(FLAG_ZERO));     break;
    case opcode::BNE: branch(!get_Flag(FLAG_ZERO));     break;

    // ==================== AND ====================
    case opcode::AND_IMMEDIATE:   do_and(fetch_imm());  break;
    case opcode::AND_ZERO_PAGE:   do_and(fetch_zp());   break;
    case opcode::AND_ZERO_PAGE_X: do_and(fetch_zpx());  break;
    case opcode::AND_ABSOLUTE:    do_and(fetch_abs());  break;
    case opcode::AND_ABSOLUTE_X:  do_and(fetch_absx()); break;
    case opcode::AND_ABSOLUTE_Y:  do_and(fetch_absy()); break;
    case opcode::AND_INDIRECT_X:  do_and(fetch_indx()); break;
    case opcode::AND_INDIRECT_Y:  do_and(fetch_indy()); break;

    // ==================== ORA ====================
    case opcode::ORA_IMMEDIATE:   do_ora(fetch_imm());  break;
    case opcode::ORA_ZERO_PAGE:   do_ora(fetch_zp());   break;
    case opcode::ORA_ZERO_PAGE_X: do_ora(fetch_zpx());  break;
    case opcode::ORA_ABSOLUTE:    do_ora(fetch_abs());  break;
    case opcode::ORA_ABSOLUTE_X:  do_ora(fetch_absx()); break;
    case opcode::ORA_ABSOLUTE_Y:  do_ora(fetch_absy()); break;
    case opcode::ORA_INDIRECT_X:  do_ora(fetch_indx()); break;
    case opcode::ORA_INDIRECT_Y:  do_ora(fetch_indy()); break;

    // ==================== EOR ====================
    case opcode::EOR_IMMEDIATE:   do_eor(fetch_imm());  break;
    case opcode::EOR_ZERO_PAGE:   do_eor(fetch_zp());   break;
    case opcode::EOR_ZERO_PAGE_X: do_eor(fetch_zpx());  break;
    case opcode::EOR_ABSOLUTE:    do_eor(fetch_abs());  break;
    case opcode::EOR_ABSOLUTE_X:  do_eor(fetch_absx()); break;
    case opcode::EOR_ABSOLUTE_Y:  do_eor(fetch_absy()); break;
    case opcode::EOR_INDIRECT_X:  do_eor(fetch_indx()); break;
    case opcode::EOR_INDIRECT_Y:  do_eor(fetch_indy()); break;

    // ==================== BIT ====================
    case opcode::BIT_ZERO_PAGE: do_bit(fetch_zp());  break;
    case opcode::BIT_ABSOLUTE:  do_bit(fetch_abs()); break;

    // ==================== ASL ====================
    case opcode::ASL_ACCUMULATOR: do_asl_acc();                break;
    case opcode::ASL_ZERO_PAGE:   do_asl_mem(addr_zp());       break;
    case opcode::ASL_ZERO_PAGE_X: do_asl_mem(addr_zpx());      break;
    case opcode::ASL_ABSOLUTE:    do_asl_mem(addr_abs());      break;
    case opcode::ASL_ABSOLUTE_X:  do_asl_mem(addr_absx());     break;

    // ==================== LSR ====================
    case opcode::LSR_ACCUMULATOR: do_lsr_acc();                break;
    case opcode::LSR_ZERO_PAGE:   do_lsr_mem(addr_zp());       break;
    case opcode::LSR_ZERO_PAGE_X: do_lsr_mem(addr_zpx());      break;
    case opcode::LSR_ABSOLUTE:    do_lsr_mem(addr_abs());      break;
    case opcode::LSR_ABSOLUTE_X:  do_lsr_mem(addr_absx());     break;

    // ==================== ROL ====================
    case opcode::ROL_ACCUMULATOR: do_rol_acc();                break;
    case opcode::ROL_ZERO_PAGE:   do_rol_mem(addr_zp());       break;
    case opcode::ROL_ZERO_PAGE_X: do_rol_mem(addr_zpx());      break;
    case opcode::ROL_ABSOLUTE:    do_rol_mem(addr_abs());      break;
    case opcode::ROL_ABSOLUTE_X:  do_rol_mem(addr_absx());     break;

    // ==================== ROR ====================
    case opcode::ROR_ACCUMULATOR: do_ror_acc();                break;
    case opcode::ROR_ZERO_PAGE:   do_ror_mem(addr_zp());       break;
    case opcode::ROR_ZERO_PAGE_X: do_ror_mem(addr_zpx());      break;
    case opcode::ROR_ABSOLUTE:    do_ror_mem(addr_abs());      break;
    case opcode::ROR_ABSOLUTE_X:  do_ror_mem(addr_absx());     break;

    // ==================== INC / DEC (memory) ====================
    case opcode::INC_ZERO_PAGE:   do_inc_mem(addr_zp());   break;
    case opcode::INC_ZERO_PAGE_X: do_inc_mem(addr_zpx());  break;
    case opcode::INC_ABSOLUTE:    do_inc_mem(addr_abs());  break;
    case opcode::INC_ABSOLUTE_X:  do_inc_mem(addr_absx()); break;

    case opcode::DEC_ZERO_PAGE:   do_dec_mem(addr_zp());   break;
    case opcode::DEC_ZERO_PAGE_X: do_dec_mem(addr_zpx());  break;
    case opcode::DEC_ABSOLUTE:    do_dec_mem(addr_abs());  break;
    case opcode::DEC_ABSOLUTE_X:  do_dec_mem(addr_absx()); break;

    // ==================== ADC ====================
    case opcode::ADC_IMMEDIATE:   do_adc(fetch_imm());  break;
    case opcode::ADC_ZERO_PAGE:   do_adc(fetch_zp());   break;
    case opcode::ADC_ZERO_PAGE_X: do_adc(fetch_zpx());  break;
    case opcode::ADC_ABSOLUTE:    do_adc(fetch_abs());  break;
    case opcode::ADC_ABSOLUTE_X:  do_adc(fetch_absx()); break;
    case opcode::ADC_ABSOLUTE_Y:  do_adc(fetch_absy()); break;
    case opcode::ADC_INDIRECT_X:  do_adc(fetch_indx()); break;
    case opcode::ADC_INDIRECT_Y:  do_adc(fetch_indy()); break;

    // ==================== SBC ====================
    case opcode::SBC_IMMEDIATE:   do_sbc(fetch_imm());  break;
    case opcode::SBC_ZERO_PAGE:   do_sbc(fetch_zp());   break;
    case opcode::SBC_ZERO_PAGE_X: do_sbc(fetch_zpx());  break;
    case opcode::SBC_ABSOLUTE:    do_sbc(fetch_abs());  break;
    case opcode::SBC_ABSOLUTE_X:  do_sbc(fetch_absx()); break;
    case opcode::SBC_ABSOLUTE_Y:  do_sbc(fetch_absy()); break;
    case opcode::SBC_INDIRECT_X:  do_sbc(fetch_indx()); break;
    case opcode::SBC_INDIRECT_Y:  do_sbc(fetch_indy()); break;

    // ==================== Flag operations ====================
    case opcode::CLC: set_Flag(FLAG_CARRY,     false); break;
    case opcode::SEC: set_Flag(FLAG_CARRY,     true);  break;
    case opcode::CLI: set_Flag(FLAG_INTERRUPT, false); break;
    case opcode::SEI: set_Flag(FLAG_INTERRUPT, true);  break;
    case opcode::CLV: set_Flag(FLAG_OVERFLOW,  false); break;
    case opcode::CLD: set_Flag(FLAG_DECIMAL,   false); break;
    case opcode::SED: set_Flag(FLAG_DECIMAL,   true);  break;

    // ==================== Stack ====================
    case opcode::PHA: push(A); break;
    case opcode::PLA:
        A = pop();
        set_Flag(FLAG_ZERO,     A == 0);
        set_Flag(FLAG_NEGATIVE, A & 0x80);
        break;
    case opcode::PHP: push(P | FLAG_BREAK | FLAG_UNUSED); break;
    case opcode::PLP: P = pop(); break;

    // ==================== Jumps / subroutines ====================
    case opcode::JMP_ABSOLUTE: {
        uint16_t a = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC = a;
        break;
    }
    case opcode::JMP_INDIRECT: {
        uint16_t ptr = bus->read(PC) | (bus->read(PC + 1) << 8);
        // Real 6502 page-boundary bug: if ptr ends in $FF, high byte is read from ptr & 0xFF00
        uint16_t hi_addr = (ptr & 0xFF00) | ((ptr + 1) & 0x00FF);
        PC = bus->read(ptr) | (bus->read(hi_addr) << 8);
        break;
    }
    case opcode::JSR: {
        uint16_t addr = bus->read(PC) | (bus->read(PC + 1) << 8);
        PC += 2;
        uint16_t ret = PC - 1;
        push((uint8_t)(ret >> 8));
        push((uint8_t)(ret & 0xFF));
        PC = addr;
        break;
    }
    case opcode::RTS: {
        uint16_t ret = pop();
        ret |= (pop() << 8);
        PC = ret + 1;
        break;
    }

    // ==================== System ====================
    case opcode::BRK: {
        if(A == 0x03) {
            halted = true;
        }
        PC++;  // skip signature byte
        push((uint8_t)(PC >> 8));
        push((uint8_t)(PC & 0xFF));
        push(P | FLAG_BREAK | FLAG_UNUSED);
        set_Flag(FLAG_INTERRUPT, true);
        PC = bus->read(0xFFFE) | (bus->read(0xFFFF) << 8);
        break;
    }
    case opcode::RTI: {
        P = pop();
        uint16_t ret = pop();
        ret |= (pop() << 8);
        PC = ret;   // RTI does NOT add 1 (unlike RTS)
        break;
    }
    case opcode::NOP: break;

    default: break;
    }
}

void cpu6502::run()
{
    while (!halted) {
        fetch();
        decode();
        execute();
    }
}