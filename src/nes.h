#pragma once
#include "bus.h"
#include "cpu2a03.h"
#include "ppu2c02.h"
#include "apu_io.h"
#include "ram2k.h"
#include "cartridge.h"
#include <memory>

class NES {
public:
    NES();
    void load_cartridge(std::shared_ptr<IMapper> mapper, const RomImage& rom);
    void reset();
    void tick(); // 1 PPU cycle

    Cpu2A03 cpu;
    Bus bus;
    std::shared_ptr<Ppu2C02> ppu;
    std::shared_ptr<ApuIo> apu;

private:
    std::shared_ptr<Ram2K> ram;
    std::shared_ptr<IMapper> cart;
};
