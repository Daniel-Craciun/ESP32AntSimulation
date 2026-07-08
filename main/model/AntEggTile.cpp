#include "AntEggTile.h"
#include "AntTile.h"
#include "QueenAntTile.h"
#include "LED_controller.h"
#include "esp_random.h"
#include "esp_log.h"
#include "Tile.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "simConfig.h"

AntEggTile::AntEggTile(SimulationController *sim_controller, TileElement *parent, uint16_t queen_chance_p) {
    this->sim_controller = sim_controller;
    this->parent = parent;

    this->color[0] = 255;
    this->color[1] = 255;
    this->color[2] = 255;

    this->queen_chance_p = queen_chance_p;
}

void AntEggTile::draw() {
    led_controller->set_pixel(parent->get_id(), color[0], color[1], color[2], 10);
    led_controller->refresh_strip();
}

void AntEggTile::_simulation_task() {
    draw();

    taskYIELD();
    vTaskDelay(pdMS_TO_TICKS(EGG_MS_HATCH_TIME));

    AntObject *ant_tile;

    /* chance to hatch a queen egg */
    if ((esp_random() % queen_chance_p) == 0) {
        ant_tile = new QueenAntTile(sim_controller, parent);
        parent->set_value(ant_tile, ETileType::QUEEN_ANT);
    }
    else {  
        ant_tile = new AntTile(sim_controller, parent);
        parent->set_value(ant_tile, ETileType::ANT);
    }

    /* draw the hatched ant */
    parent->draw();
    
    /* wait 2 seconds before moving */
    taskYIELD();
    vTaskDelay(pdMS_TO_TICKS(EGG_MS_NEW_ANT_MOVE_DELAY));

    ant_tile->start_simulation();

    vTaskDelete(NULL);
}

void egg_spawn_task(void *arg) {
    AntEggTile *tile = (AntEggTile*)arg;
    tile->_simulation_task();
}

void AntEggTile::start_simulation() {
    xTaskCreate(egg_spawn_task, "AntEggTile", 2048, this, 10, NULL);
}