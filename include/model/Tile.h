#pragma once

#include <map>
#include <vector>
#include <stdint.h>
#include "TileElement.h"

enum ETileLayoutType {
    HEXAGON_37BIT = 0,
    GRID_8X8_64BIT = 1
};

class Tile {
    private:
        std::map<uint16_t, TileElement> tiles;
        void init_hexagon_37bit_tiles();
        void init_grid_tiles(uint8_t n);
    public:
        Tile();

        void init_tiles(ETileLayoutType type);

        std::vector<uint16_t> get_neighbouring_tiles(uint16_t tile_index);
        std::vector<uint16_t> get_tiles_with_type(std::vector<uint16_t> tiles, ETileType type);

        void set_tile_value(void *value, ETileType tile_type, uint16_t tile_index);

        void draw_tile(uint16_t tile_index);

        TileElement *get_tile(uint16_t tile_index);
        size_t get_tile_count();
        std::tuple<float, uint16_t> get_tile_closest_to(ETileType type, uint16_t tile_index);
};