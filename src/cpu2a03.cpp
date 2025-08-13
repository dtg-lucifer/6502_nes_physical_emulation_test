#include "cpu2a03.h"

void Cpu2A03::reset() {
    u8 lo = bus->read(0xFFFC);
    u8 hi = bus->read(0xFFFD);
    PC = (u16)lo | ((u16)hi<<8);
    SP = 0xFD; P = 0x24; A = X = Y = 0;
    cyc = 0;
}

void Cpu2A03::run(int cpu_cycles) {
    int target = cyc + cpu_cycles;
    while (cyc < target) {
        // edge-sensitive NMI
        if (bus->lines.nmi == Line::Low) { nmi(); bus->lines.nmi = Line::High; }
        if (bus->lines.irq == Line::Low && !I) { irq(); }
        step_instruction();
    }
}

void Cpu2A03::nmi() {
    push((PC>>8)&0xFF); push(PC&0xFF); B=0; U=1; push(P&~0x10);
    I=1;
    u8 lo = bus->read(0xFFFA), hi = bus->read(0xFFFB);
    PC = (u16)lo | ((u16)hi<<8);
}

void Cpu2A03::irq() {
    push((PC>>8)&0xFF); push(PC&0xFF); B=0; U=1; push(P&~0x10);
    I=1;
    u8 lo = bus->read(0xFFFE), hi = bus->read(0xFFFF);
    PC = (u16)lo | ((u16)hi<<8);
}

void Cpu2A03::step_instruction() {
    // TODO: Replace with your complete 6502 core (no decimal mode).
    // Minimal NOP to allow skeleton to spin.
    (void)fetch(); // read opcode
    // emulate a 2-cycle NOP so the loop makes progress
    cyc++;
}
