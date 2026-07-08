#pragma once

#include <vector>
#include <tuple>
#include <stdint.h>

#include "Vector2D.h"
#include "Tile.h"

class AntUtils {
    public:
        static std::vector<std::tuple<float, uint16_t>> compute_distance_positions(
            Vector2D *target_position,
            Tile *main_tile,
            std::vector<uint16_t> neighbours,
            float *distance_sum,
            float skew = 0.5f
        );

        static uint16_t sample_distance_distribution(
            std::vector<std::tuple<float, uint16_t>> distance_positions, 
            float *distance_sum
        );

        static std::vector<std::tuple<float, uint16_t>> combine_distance_positions(
            std::vector<std::tuple<float, uint16_t>> pos1,
            std::vector<std::tuple<float, uint16_t>> pos2
        );
};