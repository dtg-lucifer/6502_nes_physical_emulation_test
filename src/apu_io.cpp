#include "apu_io.h"

std::optional<u8> ApuIo::read(u16 addr) {
    switch (addr) {
        case 0x4016: { u8 bit = pad1 & 1; pad1 >>= 1; return bit; }
        case 0x4017: { u8 bit = pad2 & 1; pad2 >>= 1; return bit; }
        default: return std::nullopt;
    }
}

bool ApuIo::write(u16 addr, u8 data) {
    if (addr == 0x4016) { // controller strobe
        strobe = data;
        return true;
    }
    if (addr == 0x4014) { // OAMDMA
        u16 base = (u16)data << 8;
        if (burn_cpu_cycles) burn_cpu_cycles(513);
        for (int i=0;i<256;i++) {
            u8 v = cpu_read ? cpu_read(base + i) : 0xFF;
            if (cpu_write) cpu_write(0x2004, v);
        }
        return true;
    }
    // APU regs not implemented
    if (addr >= 0x4000 && addr <= 0x4017) return true;
    return false;
}
