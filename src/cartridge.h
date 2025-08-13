#pragma once
#include "device.h"
#include <vector>
#include <memory>
#include <string>

struct RomImage {
    std::vector<u8> prg, chr;
    int mapper = 0;
    bool vertical_mirroring = false;
    bool has_prg_ram = false;
};

struct IMapper : public IBusDevice {
    virtual void load(const RomImage& rom) = 0;
};

// Load iNES file from disk
bool load_ines(const std::string& path, RomImage& out, std::string& err);

// Mapper factory
std::shared_ptr<IMapper> create_mapper_from_ines(const RomImage& rom);
