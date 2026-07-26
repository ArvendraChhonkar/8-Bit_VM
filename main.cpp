#include "Cpu/cpu.h"
#include "bus.h"
#include <iostream>
#include <cassert>

int main() {
    Bus bus;

    // Reset vector points to 0x8000
    bus.write(0xFFFC, 0x00);
    bus.write(0xFFFD, 0x80);

    // Program at 0x8000:
    // LDA #$10 (A9 10)
    // TAX      (AA)
    // INX      (E8)
    // STA $0200 (8D 00 02)
    bus.write(0x8000, 0xA9); // LDA Immediate
    bus.write(0x8001, 0x10);
    bus.write(0x8002, 0xAA); // TAX
    bus.write(0x8003, 0xE8); // INX
    bus.write(0x8004, 0x8D); // STA Absolute
    bus.write(0x8005, 0x00); // Low byte
    bus.write(0x8006, 0x02); // High byte

    cpu6502 cpu(&bus);
    cpu.reset();

    // Run 4 instructions
    for (int i = 0; i < 4; i++) {
        cpu.fetch();
        cpu.decode();
        cpu.execute();

        std::cout << "Step " << i << ": "
                  << "A=" << (int)cpu.A << " "
                  << "X=" << (int)cpu.X << " "
                  << "Y=" << (int)cpu.Y << " "
                  << "SP=" << (int)cpu.SP << " "
                  << "PC=" << cpu.PC << std::endl;
    }

    // Assertions (basic unit tests)
    assert(cpu.A == 0x10);             // After LDA
    assert(cpu.X == 0x11);             // After TAX + INX
    assert(bus.read(0x0200) == 0x10);  // After STA

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
