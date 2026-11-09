#include "tile.h"

#include "color.h"
#include "../util/bitwise.h"

using bitwise::bit_value;

Tile::Tile(Address& tile_address, MMU& mmu, uint size_multiplier) {
    /* Set the whole framebuffer to be black */
    for (uint x = 0; x < TILE_WIDTH_PX; x++) {
        for (uint y = 0; y < TILE_HEIGHT_PX * size_multiplier; y++) {
            buffer[pixel_index(x, y)] = GBColor::Color0;
        }
    }

    for (uint tile_line = 0; tile_line < TILE_HEIGHT_PX * size_multiplier; tile_line++) {
        /* 2 (bytes per line of pixels) * y (lines) */
        uint index_into_tile = 2 * tile_line;
        Address line_start = tile_address + index_into_tile;

        u8 pixels_1 = mmu.read(line_start);
        u8 pixels_2 = mmu.read(line_start + 1);

        std::array<u8, TILE_WIDTH_PX> pixel_line = get_pixel_line(pixels_1, pixels_2);

        for (uint x = 0; x < TILE_WIDTH_PX; x++) {
            buffer[pixel_index(x, tile_line)] = get_color(pixel_line[x]);
        }
    }
}

auto Tile::get_pixel(uint x, uint y) const -> GBColor { return buffer[pixel_index(x, y)]; }

auto Tile::get_pixel_line(u8 byte1, u8 byte2) -> std::array<u8, TILE_WIDTH_PX> {
    using bitwise::bit_value;

    std::array<u8, TILE_WIDTH_PX> pixel_line{};
    for (u8 i = 0; i < TILE_WIDTH_PX; i++) {
        u8 color_value = static_cast<u8>((bit_value(byte2, 7-i) << 1) | bit_value(byte1, 7-i));
        pixel_line[i] = color_value;
    }

    return pixel_line;
}

inline auto Tile::pixel_index(uint x, uint y) -> uint { return (y * TILE_HEIGHT_PX) + x; }
