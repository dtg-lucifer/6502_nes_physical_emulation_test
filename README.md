# NES Emulator Skeleton (C++17 + SDL2)

This is a **ready-to-compile skeleton** for a NES emulator using a clean Bus/Device
architecture, a stub PPU/APU/IO, a Mapper factory with **Mapper 0 (NROM)**, and an
SDL2 window that displays the PPU framebuffer.

It is intended as a foundation where you can **drop your existing 6502 core**
(modified to the Ricoh 2A03: no decimal mode) into `cpu2a03.cpp::step_instruction()`.

## Build

Requirements: CMake ≥ 3.16, a C++17 compiler, and SDL2 development libraries.

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j
```

## Run

```bash
./nes <path-to-rom.nes>
```

The skeleton only supports **mapper 0 (NROM)** to start with. The PPU is a stub that
produces color bars and asserts NMI on VBlank with correct frame cadence. OAM DMA
($4014) is implemented functionally and steals cycles in a simplified way.

## File layout

- `src/device.h` — base interfaces, types
- `src/bus.h/.cpp` — shared bus
- `src/cpu2a03.h/.cpp` — CPU wrapper (drop your core into `step_instruction()`)
- `src/ram2k.h/.cpp` — 2 KB internal RAM (+ mirrors)
- `src/ppu2c02.h/.cpp` — minimal PPU with registers, NMI, framebuffer
- `src/apu_io.h/.cpp` — controller + $4014 OAMDMA
- `src/cartridge.h/.cpp` — iNES loader + Mapper interface + NROM
- `src/nes.h/.cpp` — top-level wiring and clocks
- `src/main.cpp` — SDL2 front-end

## Next steps (suggested)
- Replace `Cpu2A03::step_instruction()` with your working 6502 core (no BCD).
- Flesh out PPU register behavior, scrolling, background fetch, sprite evaluation,
  and rendering into the provided framebuffer.
- Add more mappers (UxROM, CNROM, MMC1, MMC3).
- Implement proper APU or integrate an existing one.
