#pragma once

#include <stdint.h>
#include "AntObject.h"
#include "TileElement.h"
#include "SimulationController.h"

class QueenAntTile : public AntObject {
    private:
        SimulationController *sim_controller;
        TileElement *parent;
        uint8_t color[3];
        uint8_t food_level;
        int32_t ms_breed_delay;
        bool can_breed;
        bool is_busy;

        bool move_to_new_tile();

        uint16_t get_next_tile(std::vector<uint16_t> neighbours);
    public:
        QueenAntTile(SimulationController *sim_controller, TileElement *parent);

        void draw() override;

        int32_t get_ms_breed_delay() override;
        void set_ms_breed_delay(int32_t ms_delay) override;

        bool can_ant_breed() override;

        bool get_is_busy() override;
        void set_is_busy(bool busy) override;

        void start_breeding(AntObject *ant_to_breed) override;
        void end_breeding(AntObject *ant_to_breed) override;
        
        void apply_saturated_color() override;
        void apply_healthy_color() override;
        void apply_breeding_color() override;
        void apply_food_donating_color() override;
        
        uint8_t get_food_level() override;
        void set_food_level(uint8_t level) override;
        
        EAntType get_type() override;

        void start_simulation() override;
        void _moving_task();
        void _can_breed_task();
};