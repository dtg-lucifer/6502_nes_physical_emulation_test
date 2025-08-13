#include "ppu2c02.h"
#include <cstring>

std::optional<u8> Ppu2C02::read(u16 addr) {
    if (addr >= 0x2000 && addr <= 0x3FFF) {
        u16 reg = 0x2000 + (addr & 0x0007);
        switch (reg) {
            case 0x2002: { // PPUSTATUS
                u8 v = PPUSTATUS;
                PPUSTATUS &= ~(1u << 7); // clear VBlank on read
                write_toggle = false;
                return v;
            }
            case 0x2004: return 0x00; // OAMDATA (stub)
            case 0x2007: return 0x00; // PPUDATA (stub)
            default: return 0x00;
        }
    }
    return std::nullopt;
}

bool Ppu2C02::write(u16 addr, u8 data) {
    if (addr >= 0x2000 && addr <= 0x3FFF) {
        u16 reg = 0x2000 + (addr & 0x0007);
        switch (reg) {
            case 0x2000: PPUCTRL = data; return true;
            case 0x2001: PPUMASK = data; return true;
            case 0x2003: OAMADDR = data; return true;
            case 0x2004: /* OAMDATA */ return true;
            case 0x2005: write_toggle = !write_toggle; return true;
            case 0x2006: write_toggle = !write_toggle; return true;
            case 0x2007: /* PPUDATA */ return true;
        }
    }
    return false;
}

void Ppu2C02::tick() {
    // Simple frame cadence
    if (++ppu_cycle >= CYCLES_PER_FRAME) {
        ppu_cycle = 0;
        odd_frame = !odd_frame;
        begin_vblank();
        render_color_bars();
        new_frame = true;
    }
}

void Ppu2C02::begin_vblank() {
    PPUSTATUS |= (1u << 7);
    if (PPUCTRL & 0x80) { // NMI enable
        if (signal_nmi) signal_nmi();
    }
}

void Ppu2C02::render_color_bars() {
    // Simple test pattern; changes slightly per frame
    for (int y=0; y<H; ++y) {
        for (int x=0; x<W; ++x) {
            u8 bar = ((x / 32) & 7);
            u8 r = (bar & 1) ? 0xFF : 0x20;
            u8 g = (bar & 2) ? 0xFF : 0x20;
            u8 b = (bar & 4) ? 0xFF : 0x20;
            if (odd_frame && (y%2)) { u8 t=r; r=g; g=b; b=t; }
            fb[y*W + x] = (0xFFu<<24) | (r<<16) | (g<<8) | b;
        }
    }
}
