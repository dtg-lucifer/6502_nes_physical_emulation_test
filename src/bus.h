#pragma once
#include "device.h"
#include <memory>

class Bus {
public:
    CpuLines lines;

    void attach(std::shared_ptr<IBusDevice> dev);
    u8  read(u16 addr);
    void write(u16 addr, u8 data);
    void tick_all();
    u8  last_bus_value() const { return last_read; }

private:
    std::vector<std::shared_ptr<IBusDevice>> devices;
    u8 last_read = 0x00;
};
