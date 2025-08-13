#pragma once
#include "device.h"
#include <functional>

class ApuIo : public IBusDevice {
public:
    // Controller latch & shift (very simple)
    u8 strobe = 0;
    u8 pad1 = 0, pad2 = 0;

    // DMA hooks
    std::function<u8(u16)> cpu_read;
    std::function<void(u16,u8)> cpu_write;
    std::function<void(int)> burn_cpu_cycles;

    std::optional<u8> read(u16 addr) override;
    bool write(u16 addr, u8 data) override;
};
