#pragma once
#include <cstdint>
#include <optional>
#include <functional>
#include <vector>

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;

enum class Line : uint8_t { Low=0, High=1 };

struct CpuLines {
    Line reset = Line::High;
    Line nmi   = Line::High;
    Line irq   = Line::High;
    Line rdy   = Line::High;
};

struct IBusDevice {
    virtual ~IBusDevice() = default;
    virtual std::optional<u8> read(u16 addr) = 0;
    virtual bool write(u16 addr, u8 data) = 0;
    virtual void tick() {}
};
