#pragma once

#include <stdint.h>

class Vector2D {
    public:
        Vector2D(uint8_t in_x, uint8_t in_y);
        Vector2D();

        uint8_t x;
        uint8_t y;

        float distance_to(Vector2D *vec);
};