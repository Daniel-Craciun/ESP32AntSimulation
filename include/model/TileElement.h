#pragma once

#include <map>
#include <vector>
#include <stdint.h>
#include "Vector2D.h"

enum ETileType {
    NONE = 0,
    ANT = 1,
    QUEEN_ANT = 2,
    FOOD = 3,
    EGG = 4
};

class Tile;

class TileElement {    
    private:
        uint16_t id;
        std::vector<uint16_t> neighbouring_tiles;
        Tile *parent;
        ETileType tile_type;
        Vector2D position;
        void *value;
    public:
        TileElement(Tile *parent, uint16_t id, uint8_t x, uint8_t y);
        ~TileElement();

        void set_neighbouring_tiles(std::vector<uint16_t> tiles);
        std::vector<uint16_t> get_neighbouring_tiles();

        void set_value(void *tile_value, ETileType tile_type);
        void *get_value();

        void draw();

        uint16_t get_id();
        ETileType get_type();
        Tile *get_parent();
        Vector2D *get_position();

        bool is_tile_occupied();
};