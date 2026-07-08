#pragma once

#include <stdint.h>
#include "TileElement.h"
#include "SimulationController.h"

class AntEggTile {
    private:
        SimulationController *sim_controller;
        TileElement *parent;
        uint8_t color[3];
        uint16_t queen_chance_p;
    public:
        AntEggTile(SimulationController *sim_controller, TileElement *parent, uint16_t queen_chance_p);
        void draw();
        void start_simulation();
        void _simulation_task();
};