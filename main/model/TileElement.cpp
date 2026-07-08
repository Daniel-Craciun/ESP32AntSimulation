#include "TileElement.h"
#include "AntTile.h"
#include "QueenAntTile.h"
#include "FoodTile.h"
#include "AntEggTile.h"
#include <cstdlib>
#include "esp_log.h"
#include "LED_controller.h"

TileElement::TileElement(Tile *parent, uint16_t id, uint8_t x, uint8_t y) {
    this->parent = parent;
    this->id = id;
    this->position = Vector2D(x, y);
    this->neighbouring_tiles = {};
    this->tile_type = ETileType::NONE;
    this->value = NULL;
}


TileElement::~TileElement() {
    if (value != NULL) {
        free(value);
        value = NULL;
    }
}


void TileElement::set_neighbouring_tiles(std::vector<uint16_t> tiles) {
    neighbouring_tiles = tiles;
}


std::vector<uint16_t> TileElement::get_neighbouring_tiles() {
    return neighbouring_tiles;
}


void TileElement::set_value(void *tile_value, ETileType tile_type) {
    value = tile_value;
    this->tile_type = tile_type;
}


void *TileElement::get_value() {
    return value;
}


void TileElement::draw() {
    if (value == NULL) {
        led_controller->set_pixel(id, 0, 0, 0, 0);
        led_controller->refresh_strip();
        return;
    }

    switch (tile_type) {
        case ETileType::ANT: {
            AntTile *tile = (AntTile*)(value);
            tile->draw();
            break;
        }
        case ETileType::QUEEN_ANT: {
            QueenAntTile *tile = (QueenAntTile*)(value);
            tile->draw();
            break;
        }
        case ETileType::FOOD: {
            FoodTile *tile = (FoodTile*)(value);
            tile->draw();
            break;
        }
        case ETileType::EGG: {
            AntEggTile *tile = (AntEggTile*)(value);
            tile->draw();
            break;
        }
        default: {
            break;
        }
    }
}


uint16_t TileElement::get_id() {
    return id;
}


Tile *TileElement::get_parent() {
    return parent;
}


bool TileElement::is_tile_occupied() {
    return tile_type != ETileType::NONE;
}


ETileType TileElement::get_type() {
    return tile_type;
}


Vector2D *TileElement::get_position() {
    return &position;
}