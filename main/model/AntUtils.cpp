#include "AntUtils.h"
#include "ProbabilityTable.h"
#include "esp_log.h"

std::vector<std::tuple<float, uint16_t>> AntUtils::compute_distance_positions(
    Vector2D *target_position,
    Tile *main_tile,
    std::vector<uint16_t> neighbours,
    float *distance_sum,
    float skew
) {
    std::vector<std::tuple<float, uint16_t>> neighbour_positions;

    /* calculate the sum of the distances by applying the formula 
        d = 1 / (x + skew)
    */
    for (int i = 0; i < neighbours.size(); i++) {
        Vector2D *neighbour_position = main_tile->get_tile(neighbours[i])->get_position();
        float distance = 1 / (target_position->distance_to(neighbour_position) + skew);

        neighbour_positions.push_back(std::make_tuple(distance, neighbours[i]));

        *distance_sum += distance;
    }

    return neighbour_positions;
}


uint16_t AntUtils::sample_distance_distribution(
    std::vector<std::tuple<float, uint16_t>> distance_positions, 
    float *distance_sum
) {
    /* construct the probability distribution based on the positions */
    std::vector<std::tuple<float, uint16_t>> distribution;

    for (int i = 0; i < distance_positions.size(); i++) {
        std::tuple<float, uint16_t> entry = std::make_tuple(
            std::get<0>(distance_positions[i]) / *distance_sum,
            std::get<1>(distance_positions[i])
        );

        distribution.push_back(entry);
    }

    ProbabilityTable<uint16_t> distance_table = ProbabilityTable(distribution);
    return distance_table.sample();
}


std::vector<std::tuple<float, uint16_t>> AntUtils::combine_distance_positions(
    std::vector<std::tuple<float, uint16_t>> pos1,
    std::vector<std::tuple<float, uint16_t>> pos2
) {
    if (pos1.size() == 0) return pos2;
    if (pos2.size() == 0) return pos1;
    if (pos1.size() != pos2.size()) return pos1;

    std::vector<std::tuple<float, uint16_t>> new_positions;

    for (int i = 0; i < pos1.size(); i++) {
        std::tuple<float, uint16_t> combined_tuple = std::make_tuple(
            std::get<0>(pos1[i]) + std::get<0>(pos2[i]),
            std::get<1>(pos1[i])
        );

        new_positions.push_back(combined_tuple);
    }

    return new_positions;
}