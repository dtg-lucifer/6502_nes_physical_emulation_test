#pragma once
#include "device.h"
#include <array>

class Ram2K : public IBusDevice {
public:
    std::array<u8, 2048> mem{};

    std::optional<u8> read(u16 addr) override {
        if (addr < 0x2000) return mem[addr & 0x07FF];
        return std::nullopt;
    }
    bool write(u16 addr, u8 data) override {
        if (addr < 0x2000) { mem[addr & 0x07FF] = data; return true; }
        return false;
    }
};
