#include "Cpu/cpu.h"
#include "bus.h"
#include <iostream>
#include <cassert>
#include <cstring>

// Helper: zero the bus, write a program, set reset vector, create CPU
static void setup(cpu6502& cpu, Bus& bus, uint16_t start,
                  const uint8_t* program, size_t len) {
    bus.write(0xFFFC, start & 0xFF);
    bus.write(0xFFFD, start >> 8);
    for (size_t i = 0; i < len; i++)
        bus.write(start + i, program[i]);
    cpu.reset();
}

// Helper: run N instructions
static void step(cpu6502& cpu, int n) {
    for (int i = 0; i < n; i++) {
        cpu.fetch();
        cpu.decode();
        cpu.execute();
    }
}

int main() {
    // ============================================================
    // TEST 1 — LDA #$10 ; TAX ; INX ; STA $0200
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA9, 0x10,             // LDA #$10
            0xAA,                   // TAX
            0xE8,                   // INX
            0x8D, 0x00, 0x02        // STA $0200
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 4);

        assert(cpu.A == 0x10);
        assert(cpu.X == 0x11);
        assert(bus.read(0x0200) == 0x10);
        std::cout << "TEST 1 (LDA/TAX/INX/STA) passed\n";
    }

    // ============================================================
    // TEST 2 — ADC: 0x7F + 0x01 → V=1, A=0x80
    // (catches the classic V-flag bug)
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA9, 0x7F,             // LDA #$7F
            0x18,                   // CLC
            0x69, 0x01              // ADC #$01
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 3);

        assert(cpu.A == 0x80);
        assert(cpu.get_Flag(cpu.FLAG_OVERFLOW));
        assert(cpu.get_Flag(cpu.FLAG_NEGATIVE));
        assert(!cpu.get_Flag(cpu.FLAG_CARRY));
        assert(!cpu.get_Flag(cpu.FLAG_ZERO));
        std::cout << "TEST 2 (ADC overflow) passed\n";
    }

    // ============================================================
    // TEST 3 — SBC: 0x10 - 0x01 → A=0x0F, C=1
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA9, 0x10,             // LDA #$10
            0x38,                   // SEC  (C=1 → no borrow)
            0xE9, 0x01              // SBC #$01
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 3);

        assert(cpu.A == 0x0F);
        assert(cpu.get_Flag(cpu.FLAG_CARRY));   // no borrow
        assert(!cpu.get_Flag(cpu.FLAG_OVERFLOW));
        std::cout << "TEST 3 (SBC) passed\n";
    }

    // ============================================================
    // TEST 4 — Counted loop: fill $0200..$0204 with 0,1,2,3,4
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA2, 0x00,             // LDX #$00
            0x8A,                   // TXA        <- loop start ($8002)
            0x9D, 0x00, 0x02,       // STA $0200,X
            0xE8,                   // INX
            0xE0, 0x05,             // CPX #$05
            0xD0, 0xF7,             // BNE $8002  (back to TXA)
            0xEA                    // NOP
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 40);              // ~35 instructions needed; 40 is safe

        for (int i = 0; i < 5; i++)
            assert(bus.read(0x0200 + i) == i);
        std::cout << "TEST 4 (loop) passed\n";
    }

    // ============================================================
    // TEST 5 — Subroutine: JSR/RTS
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        // $8000: JSR $8010 ; LDA #$01 ; NOP
        // $8010: LDA #$42 ; RTS
        const uint8_t prog[] = {
            0x20, 0x10, 0x80,       // JSR $8010
            0xA9, 0x01,             // LDA #$01
            0xEA                    // NOP
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));

        // subroutine at $8010
        bus.write(0x8010, 0xA9); bus.write(0x8011, 0x42);
        bus.write(0x8012, 0x60);

        step(cpu, 6);

        assert(cpu.A == 0x01);      // LDA #$01 after RTS ran
        std::cout << "TEST 5 (JSR/RTS) passed\n";
    }

    // ============================================================
    // TEST 6 — CMP with the N-flag edge case
    // A=0x90, CMP #$10 → diff=0x80, N=1, C=1
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA9, 0x90,             // LDA #$90
            0xC9, 0x10              // CMP #$10
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 2);

        assert(cpu.A == 0x90);
        assert(cpu.get_Flag(cpu.FLAG_CARRY));    // 0x90 >= 0x10
        assert(cpu.get_Flag(cpu.FLAG_NEGATIVE)); // (0x90-0x10)=0x80 → bit7 set
        assert(!cpu.get_Flag(cpu.FLAG_ZERO));
        std::cout << "TEST 6 (CMP N-flag edge) passed\n";
    }

    // ============================================================
    // TEST 7 — Stack: PHA / PLA
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA9, 0xAB,             // LDA #$AB
            0x48,                   // PHA
            0xA9, 0x00,             // LDA #$00
            0x68                    // PLA
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 4);

        assert(cpu.A == 0xAB);
        std::cout << "TEST 7 (PHA/PLA) passed\n";
    }

    // ============================================================
    // TEST 8 — Shift: ASL A on 0x96 → 0x2C, C=1
    // ============================================================
    {
        Bus bus;
        cpu6502 cpu(&bus);

        const uint8_t prog[] = {
            0xA9, 0x96,             // LDA #$96
            0x0A                    // ASL A
        };
        setup(cpu, bus, 0x8000, prog, sizeof(prog));
        step(cpu, 2);

        assert(cpu.A == 0x2C);
        assert(cpu.get_Flag(cpu.FLAG_CARRY));   // old bit 7 was 1
        std::cout << "TEST 8 (ASL) passed\n";
    }

    std::cout << "\nAll tests passed!\n";
    return 0;
}