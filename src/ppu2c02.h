#pragma once
#include "device.h"
#include <array>

// Minimal PPU stub: exposes CPU-visible registers and produces a color-bar frame.
class Ppu2C02 : public IBusDevice {
public:
    // Callback to assert NMI on VBlank
    std::function<void()> signal_nmi;

    // CPU-visible registers
    u8 PPUCTRL = 0;   // $2000
    u8 PPUMASK = 0;   // $2001
    u8 PPUSTATUS = 0; // $2002: bit7 VBlank
    u8 OAMADDR = 0;   // $2003
    // $2004 OAMDATA handled via writes here
    // $2005 PPUSCROLL
    // $2006 PPUADDR
    // $2007 PPUDATA

    // Framebuffer (RGBA8888)
    static constexpr int W = 256;
    static constexpr int H = 240;
    std::array<u32, W*H> fb{};

    // Expose for renderer
    const u32* frame() const { return fb.data(); }
    bool frame_ready() const { return new_frame; }
    void consume_frame() { new_frame = false; }

    // IBusDevice
    std::optional<u8> read(u16 addr) override;
    bool write(u16 addr, u8 data) override;
    void tick() override;

private:
    // Timing: ~89342 PPU cycles per NTSC frame
    static constexpr int CYCLES_PER_FRAME = 89342;
    int ppu_cycle = 0;
    bool odd_frame = false;
    bool new_frame = false;

    // Internal toggles for $2005/$2006 writes (not used in stub)
    bool write_toggle = false;

    void begin_vblank();
    void render_color_bars();
};
