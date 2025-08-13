#include "cartridge.h"
#include <fstream>

namespace {
struct MapperNROM : public IMapper {
    std::vector<u8> prg;
    std::vector<u8> chr;
    std::vector<u8> prg_ram;
    bool nrom_128 = false; // 16KB

    void load(const RomImage& rom) override {
        prg = rom.prg;
        chr = rom.chr;
        nrom_128 = (prg.size() == 16*1024);
        if (rom.has_prg_ram) prg_ram.resize(8*1024);
    }

    std::optional<u8> read(u16 a) override {
        if (a >= 0x6000 && a <= 0x7FFF) {
            if (!prg_ram.empty()) return prg_ram[a - 0x6000];
            return std::nullopt;
        }
        if (a >= 0x8000) {
            u32 off = a - 0x8000;
            if (nrom_128) off &= 0x3FFF; // mirror 16KB to fill 32KB
            return prg[off % prg.size()];
        }
        return std::nullopt;
    }
    bool write(u16 a, u8 v) override {
        if (a >= 0x6000 && a <= 0x7FFF) {
            if (!prg_ram.empty()) { prg_ram[a - 0x6000] = v; return true; }
            return true; // ignore
        }
        return false;
    }
};
} // anon

bool load_ines(const std::string& path, RomImage& out, std::string& err) {
    std::ifstream f(path, std::ios::binary);
    if (!f) { err = "Failed to open ROM"; return false; }
    u8 h[16]; f.read((char*)h, 16);
    if (!f || h[0]!='N' || h[1]!='E' || h[2]!='S' || h[3]!=0x1A) { err="Bad iNES header"; return false; }
    int prg_banks = h[4];
    int chr_banks = h[5];
    int flags6 = h[6], flags7 = h[7];
    out.vertical_mirroring = flags6 & 1;
    out.mapper = ((flags7>>4)<<4) | (flags6>>4);
    bool has_trainer = flags6 & 0x04;
    if (has_trainer) f.seekg(512, std::ios::cur);
    out.prg.resize(prg_banks * 16384);
    out.chr.resize(chr_banks * 8192);
    f.read((char*)out.prg.data(), out.prg.size());
    if (!out.prg.empty() && !f) { err="Short read PRG"; return false; }
    if (!out.chr.empty()) f.read((char*)out.chr.data(), out.chr.size());
    out.has_prg_ram = true; // common
    return true;
}

std::shared_ptr<IMapper> create_mapper_from_ines(const RomImage& rom) {
    if (rom.mapper == 0) return std::make_shared<MapperNROM>();
    return nullptr;
}
