#pragma once

#include "address.h"
#include "options.h"
#include "cartridge/cartridge.h"

#include <array>

class Gameboy;

class MMU {
public:
    MMU(Gameboy& inGb, Options& options);

    auto read(const Address& address) const -> u8;
    void write(const Address& address, u8 byte);

private:
    auto boot_rom_active() const -> bool;

    auto read_io(const Address& address) const -> u8;
    void write_io(const Address& address, u8 byte);

    auto unmapped_io_read(const Address& address) const -> u8;
    void unmapped_io_write(const Address& address, u8 byte);

    void dma_transfer(u8 byte);

    Gameboy& gb;
    Options& options;

    std::array<u8, 0x8000> work_ram{};
    std::array<u8, 0xA0> oam_ram{};
    std::array<u8, 0x80> high_ram{};

    ByteRegister disable_boot_rom_switch;

    friend class Debugger;
};
