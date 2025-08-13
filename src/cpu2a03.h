#pragma once
#include "bus.h"

class Cpu2A03 {
public:
    // registers
    u16 PC = 0;
    u8  SP = 0xFD;
    u8  A = 0, X = 0, Y = 0;
    union { u8 P = 0x24; struct { u8 C:1; u8 Z:1; u8 I:1; u8 D:1; u8 B:1; u8 U:1; u8 V:1; u8 N:1; }; };

    void connect(Bus* b) { bus = b; }
    void reset();
    void run(int cpu_cycles);
    int  cycles() const { return cyc; }

private:
    Bus* bus = nullptr;
    int cyc = 0;

    u8  fetch() { u8 v = bus->read(PC++); cyc++; return v; }
    u8  read(u16 a){ cyc++; return bus->read(a); }
    void write(u16 a,u8 v){ cyc++; bus->write(a,v); }

    void step_instruction(); // TODO: plug your core here

    void nmi();
    void irq();
    void push(u8 v){ write(0x0100 | SP--, v); }
    u8   pop(){ return read(0x0100 | ++SP); }
};
