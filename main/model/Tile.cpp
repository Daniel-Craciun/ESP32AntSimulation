#include "Tile.h"

Tile::Tile() {
    tiles = {};
};


std::vector<uint16_t> Tile::get_neighbouring_tiles(uint16_t tile_index) {
    return tiles.at(tile_index).get_neighbouring_tiles();
}


std::vector<uint16_t> Tile::get_tiles_with_type(std::vector<uint16_t> tiles, ETileType type) {
    std::vector<uint16_t> valid_tiles = {};

    for (int i = 0; i < tiles.size(); i++) {
        TileElement *tile = get_tile(tiles[i]);

        if (tile->get_type() == type) {
            valid_tiles.push_back(tiles[i]);
        }
    }

    return valid_tiles;
}


void Tile::set_tile_value(void *value, ETileType tile_type, uint16_t tile_index) {
    tiles.at(tile_index).set_value(value, tile_type);
}


void Tile::draw_tile(uint16_t tile_index) {
    tiles.at(tile_index).draw();
}


void Tile::init_tiles(ETileLayoutType type) {
    if (type == ETileLayoutType::HEXAGON_37BIT) {
        init_hexagon_37bit_tiles();
    }
    else if (type == ETileLayoutType::GRID_8X8_64BIT) {
        init_grid_tiles(8);
    }
}


TileElement *Tile::get_tile(uint16_t tile_index) {
    return &tiles.at(tile_index);
}


size_t Tile::get_tile_count() {
    return tiles.size();
}


std::tuple<float, uint16_t> Tile::get_tile_closest_to(ETileType type, uint16_t tile_index) {
    Vector2D *tile_vec = get_tile(tile_index)->get_position();

    float min_dist = __FLT_MAX__;
    uint16_t target_id = UINT16_MAX;

    /* iterate each tile */
    for (auto &tile_pair : tiles) {
        if (tile_pair.second.get_type() != type) continue;

        /* compute the distance to the nearest valid tile */
        float dist_to_tile = tile_pair.second.get_position()->distance_to(tile_vec);

        if (dist_to_tile < min_dist) {
            min_dist = dist_to_tile;
            target_id = tile_pair.second.get_id();
        }
    }

    return std::make_tuple(min_dist, target_id);
}


void Tile::init_hexagon_37bit_tiles() {
    /* Row 0 */

    /* Tile 0 */
    TileElement *tile0 = new TileElement(this, 0, 3, 0);
    tile0->set_neighbouring_tiles({1, 4, 5});
    tiles.insert({0, *tile0});

    /* Tile 1 */
    TileElement *tile1 = new TileElement(this, 1, 5, 0);
    tile1->set_neighbouring_tiles({0, 2, 5, 6});
    tiles.insert({1, *tile1});

    /* Tile 2 */
    TileElement *tile2 = new TileElement(this, 2, 7, 0);
    tile2->set_neighbouring_tiles({1, 3, 6, 7});
    tiles.insert({2, *tile2});

    /* Tile 3 */
    TileElement *tile3 = new TileElement(this, 3, 9, 0);
    tile3->set_neighbouring_tiles({2, 7, 8});
    tiles.insert({3, *tile3});


    /* Row 1 */

    /* Tile 4 */
    TileElement *tile4 = new TileElement(this, 4, 2, 1);
    tile4->set_neighbouring_tiles({5, 9, 10, 0});
    tiles.insert({4, *tile4});

    /* Tile 5 */
    TileElement *tile5 = new TileElement(this, 5, 4, 1);
    tile5->set_neighbouring_tiles({4, 6, 10, 11, 0, 1});
    tiles.insert({5, *tile5});

    /* Tile 6 */
    TileElement *tile6 = new TileElement(this, 6, 6, 1);
    tile6->set_neighbouring_tiles({5, 7, 11, 12, 1, 2});
    tiles.insert({6, *tile6});

    /* Tile 7 */
    TileElement *tile7 = new TileElement(this, 7, 8, 1);
    tile7->set_neighbouring_tiles({6, 8, 12, 13, 2, 3});
    tiles.insert({7, *tile7});

    /* Tile 8 */
    TileElement *tile8 = new TileElement(this, 8, 10, 1);
    tile8->set_neighbouring_tiles({7, 13, 14, 3});
    tiles.insert({8, *tile8});


    /* Row 2 */

    /* Tile 9 */
    TileElement *tile9 = new TileElement(this, 9, 1, 2);
    tile9->set_neighbouring_tiles({10, 15, 16, 4});
    tiles.insert({9, *tile9});

    /* Tile 10 */
    TileElement *tile10 = new TileElement(this, 10, 3, 2);
    tile10->set_neighbouring_tiles({9, 11, 16, 17, 4, 5});
    tiles.insert({10, *tile10});

    /* Tile 11 */
    TileElement *tile11 = new TileElement(this, 11, 5, 2);
    tile11->set_neighbouring_tiles({10, 12, 17, 18, 5, 6});
    tiles.insert({11, *tile11});

    /* Tile 12 */
    TileElement *tile12 = new TileElement(this, 12, 7, 2);
    tile12->set_neighbouring_tiles({11, 13, 18, 19, 6, 7});
    tiles.insert({12, *tile12});

    /* Tile 13 */
    TileElement *tile13 = new TileElement(this, 13, 9, 2);
    tile13->set_neighbouring_tiles({12, 14, 19, 20, 7, 8});
    tiles.insert({13, *tile13});

    /* Tile 14 */
    TileElement *tile14 = new TileElement(this, 14, 11, 2);
    tile14->set_neighbouring_tiles({13, 20, 21, 8});
    tiles.insert({14, *tile14});


    /* Row 3 */

    /* Tile 15 */
    TileElement *tile15 = new TileElement(this, 15, 0, 3);
    tile15->set_neighbouring_tiles({16, 22, 9});
    tiles.insert({15, *tile15});

    /* Tile 16 */
    TileElement *tile16 = new TileElement(this, 16, 2, 3);
    tile16->set_neighbouring_tiles({15, 17, 22, 23, 9, 10});
    tiles.insert({16, *tile16});

    /* Tile 17 */
    TileElement *tile17 = new TileElement(this, 17, 4, 3);
    tile17->set_neighbouring_tiles({16, 18, 23, 24, 10, 11});
    tiles.insert({17, *tile17});

    /* Tile 18 */
    TileElement *tile18 = new TileElement(this, 18, 6, 3);
    tile18->set_neighbouring_tiles({17, 19, 24, 25, 11, 12});
    tiles.insert({18, *tile18});

    /* Tile 19 */
    TileElement *tile19 = new TileElement(this, 19, 8, 3);
    tile19->set_neighbouring_tiles({18, 20, 25, 26, 12, 13});
    tiles.insert({19, *tile19});

    /* Tile 20 */
    TileElement *tile20 = new TileElement(this, 20, 10, 3);
    tile20->set_neighbouring_tiles({19, 21, 26, 27, 13, 14});
    tiles.insert({20, *tile20});

    /* Tile 21 */
    TileElement *tile21 = new TileElement(this, 21, 12, 3);
    tile21->set_neighbouring_tiles({20, 27, 14});
    tiles.insert({21, *tile21});


    /* Row 4 */

    /* Tile 22 */
    TileElement *tile22 = new TileElement(this, 22, 1, 4);
    tile22->set_neighbouring_tiles({23, 28, 15, 16});
    tiles.insert({22, *tile22});

    /* Tile 23 */
    TileElement *tile23 = new TileElement(this, 23, 3, 4);
    tile23->set_neighbouring_tiles({22, 24, 28, 29, 16, 17});
    tiles.insert({23, *tile23});

    /* Tile 24 */
    TileElement *tile24 = new TileElement(this, 24, 5, 4);
    tile24->set_neighbouring_tiles({23, 25, 29, 30, 17, 18});
    tiles.insert({24, *tile24});

    /* Tile 25 */
    TileElement *tile25 = new TileElement(this, 25, 7, 4);
    tile25->set_neighbouring_tiles({24, 26, 30, 31, 18, 19});
    tiles.insert({25, *tile25});

    /* Tile 26 */
    TileElement *tile26 = new TileElement(this, 26, 9, 4);
    tile26->set_neighbouring_tiles({25, 27, 31, 32, 19, 20});
    tiles.insert({26, *tile26});

    /* Tile 27 */
    TileElement *tile27 = new TileElement(this, 27, 11, 4);
    tile27->set_neighbouring_tiles({26, 32, 20, 21});
    tiles.insert({27, *tile27});


    /* Row 5 */

    /* Tile 28 */
    TileElement *tile28 = new TileElement(this, 28, 2, 5);
    tile28->set_neighbouring_tiles({29, 33, 22, 23});
    tiles.insert({28, *tile28});

    /* Tile 29 */
    TileElement *tile29 = new TileElement(this, 29, 4, 5);
    tile29->set_neighbouring_tiles({28, 30, 33, 34, 23, 24});
    tiles.insert({29, *tile29});

    /* Tile 30 */
    TileElement *tile30 = new TileElement(this, 30, 6, 5);
    tile30->set_neighbouring_tiles({29, 31, 34, 35, 24, 25});
    tiles.insert({30, *tile30});

    /* Tile 31 */
    TileElement *tile31 = new TileElement(this, 31, 8, 5);
    tile31->set_neighbouring_tiles({30, 32, 35, 36, 25, 26});
    tiles.insert({31, *tile31});

    /* Tile 32 */
    TileElement *tile32 = new TileElement(this, 32, 10, 5);
    tile32->set_neighbouring_tiles({31, 36, 26, 27});
    tiles.insert({32, *tile32});


    /* Row 6 */

    /* Tile 33 */
    TileElement *tile33 = new TileElement(this, 33, 3, 6);
    tile33->set_neighbouring_tiles({34, 28, 29});
    tiles.insert({33, *tile33});

    /* Tile 34 */
    TileElement *tile34 = new TileElement(this, 34, 5, 6);
    tile34->set_neighbouring_tiles({33, 35, 29, 30});
    tiles.insert({34, *tile34});

    /* Tile 35 */
    TileElement *tile35 = new TileElement(this, 35, 7, 6);
    tile35->set_neighbouring_tiles({34, 36, 30, 31});
    tiles.insert({35, *tile35});

    /* Tile 36 */
    TileElement *tile36 = new TileElement(this, 36, 9, 6);
    tile36->set_neighbouring_tiles({35, 31, 32});
    tiles.insert({36, *tile36});
}


void Tile::init_grid_tiles(uint8_t n) {
    for (int row = 0; row < n; row++) {
        for (int col = 0; col < n; col++) {

            uint16_t tileId = row * n + col;

            uint8_t x = 3 + 2 * col;
            uint8_t y = 2 * row;

            TileElement* tile = new TileElement(this, tileId, x, y);

            std::vector<uint16_t> neighbours;

            /* populate adjacent tiles */
            if (col > 0) neighbours.push_back(tileId - 1);
            if (col < n - 1) neighbours.push_back(tileId + 1);
            if (row > 0) neighbours.push_back(tileId - n);
            if (row < n - 1) neighbours.push_back(tileId + n);
            if (row > 0 && col > 0) neighbours.push_back(tileId - n - 1);
            if (row > 0 && col < n - 1) neighbours.push_back(tileId - n + 1);
            if (row < n - 1 && col > 0) neighbours.push_back(tileId + n - 1);
            if (row < n - 1 && col < n - 1) neighbours.push_back(tileId + n + 1);

            tile->set_neighbouring_tiles(neighbours);

            tiles.insert({tileId, *tile});
        }
    }
}