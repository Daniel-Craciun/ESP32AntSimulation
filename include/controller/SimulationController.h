#pragma once

#include "Tile.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "ProbabilityTable.h"

class SimulationController {
    private:
        ProbabilityTable<uint8_t> *food_probability;
        ProbabilityTable<uint8_t> *egg_count_probability;
        Tile *main_tile;
        SemaphoreHandle_t tile_semaphore;
    public:
        SimulationController(ETileLayoutType layout);
        
        BaseType_t take_tile_semaphore();
        void give_tile_semaphore();

        void start_ant_simulation();
        void generate_ant_food();
        void spawn_ant_egg(uint16_t tile_index, uint16_t queen_chance_p);
};