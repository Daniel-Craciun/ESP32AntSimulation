#pragma once

#include <stdint.h>
#include "TileElement.h"

class FoodTile {
    private:
        TileElement *parent;
    public:
        FoodTile(TileElement *parent);
        void draw();
};