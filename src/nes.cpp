#include "nes.h"

NES::NES() {
    ram = std::make_shared<Ram2K>();
    ppu = std::make_shared<Ppu2C02>();
    apu = std::make_shared<ApuIo>();

    bus.attach(ram);
    bus.attach(ppu);
    bus.attach(apu);

    cpu.connect(&bus);

    // Wire PPU NMI
    ppu->signal_nmi = [&]{ bus.lines.nmi = Line::Low; };

    // DMA helpers
    apu->cpu_read  = [&](u16 a){ return bus.read(a); };
    apu->cpu_write = [&](u16 a,u8 v){ bus.write(a,v); };
    apu->burn_cpu_cycles = [&](int n){ cpu.run(n); };
}

void NES::load_cartridge(std::shared_ptr<IMapper> mapper, const RomImage& rom) {
    cart = std::move(mapper);
    cart->load(rom);
    bus.attach(cart);
}

void NES::reset() {
    cpu.reset();
}

void NES::tick() {
    bus.tick_all();      // runs PPU/APU one step
    static int div = 0;
    if ((div++ % 3) == 0) cpu.run(1); // CPU runs at PPU/3
}
