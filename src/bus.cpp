#include "bus.h"
#include <optional>

void Bus::attach(std::shared_ptr<IBusDevice> dev) { devices.push_back(std::move(dev)); }

u8 Bus::read(u16 addr) {
    for (auto& d : devices) {
        if (auto v = d->read(addr)) { last_read = *v; return *v; }
    }
    return last_read = 0xFF; // open-bus simple model
}

void Bus::write(u16 addr, u8 data) {
    last_read = data;
    for (auto& d : devices) if (d->write(addr, data)) return;
}

void Bus::tick_all() {
    for (auto& d : devices) d->tick();
}
