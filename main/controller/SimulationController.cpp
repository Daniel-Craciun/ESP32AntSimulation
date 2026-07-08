#include "SimulationController.h"
#include "Tile.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_random.h"
#include "esp_log.h"
#include "AntTile.h"
#include "QueenAntTile.h"
#include "FoodTile.h"
#include "AntEggTile.h"
#include <cmath>
#include "ProbabilityTable.h"
#include "simConfig.h"

void food_task_fn(void *arg) {
    SimulationController *sim = (SimulationController*)arg;
    sim->generate_ant_food();
}


void SimulationController::generate_ant_food() {
    uint8_t attempts = 0;

    while (1) {
        if (take_tile_semaphore()) {
            /* pick a random location for food to spawn */
            uint16_t food_location = esp_random() % main_tile->get_tile_count();
            TileElement *target_tile = main_tile->get_tile(food_location);

            if (target_tile->is_tile_occupied()) {
                attempts++;

                give_tile_semaphore();

                if (attempts >= SIM_FOOD_MAX_SPAWN_ATTEMPTS) {
                    attempts = 0;

                    taskYIELD();
                    vTaskDelay(pdMS_TO_TICKS(SIM_MS_FOOD_SPAWN_DURATION));
                }

                continue;
            }

            /* find all valid tiles to generate food on */
            std::vector<uint16_t> neighbours = target_tile->get_neighbouring_tiles();
            std::vector<uint16_t> valid_tiles = main_tile->get_tiles_with_type(neighbours, ETileType::NONE);

            /* always create food on the randomly chosen tile */
            FoodTile *foodTile = new FoodTile(target_tile);

            target_tile->set_value(foodTile, ETileType::FOOD);
            target_tile->draw();

            /* generate n-1 food tiles */
            uint8_t food_count = food_probability->sample() - 1;
            food_count = std::min(food_count, (uint8_t)valid_tiles.size());

            for (int i = 0; i < food_count; i++) {
                target_tile = main_tile->get_tile(valid_tiles[i]);
                foodTile = new FoodTile(target_tile);

                target_tile->set_value(foodTile, ETileType::FOOD);
                target_tile->draw();
            }
            
            give_tile_semaphore();
        }

        taskYIELD();
        vTaskDelay(pdMS_TO_TICKS(SIM_MS_FOOD_SPAWN_DURATION));
    }
}


void SimulationController::spawn_ant_egg(uint16_t tile_index, uint16_t queen_chance_p) {
    if (take_tile_semaphore()) {
        /* get a list of all valid tiles the egg could spawn on */
        TileElement *target_tile = main_tile->get_tile(tile_index);
        std::vector<uint16_t> neighbours = target_tile->get_neighbouring_tiles();
        std::vector<uint16_t> valid_tiles = main_tile->get_tiles_with_type(neighbours, ETileType::NONE);

        if (valid_tiles.size() <= 0) {
            give_tile_semaphore();
            return;
        }

        /* compute a random tile out of the valid squares */
        uint16_t egg_location = valid_tiles[esp_random() % valid_tiles.size()];
        TileElement *tile_to_spawn = main_tile->get_tile(egg_location);

        /* spawn the egg on the random tile */
        AntEggTile *egg_tile = new AntEggTile(this, tile_to_spawn, queen_chance_p);
        tile_to_spawn->set_value(egg_tile, ETileType::EGG);

        egg_tile->start_simulation();

        /* find all valid tiles to generate eggs on */
        neighbours = tile_to_spawn->get_neighbouring_tiles();
        valid_tiles = main_tile->get_tiles_with_type(neighbours, ETileType::NONE);

        /* generate n-1 egg tiles */
        uint8_t egg_count = egg_count_probability->sample() - 1;
        egg_count = std::min(egg_count, (uint8_t)valid_tiles.size());

        /* create additional neighbouring eggs */
        for (int i = 0; i < egg_count; i++) {
            tile_to_spawn = main_tile->get_tile(valid_tiles[i]);
            egg_tile = new AntEggTile(this, tile_to_spawn, queen_chance_p);

            tile_to_spawn->set_value(egg_tile, ETileType::EGG);
            tile_to_spawn->draw();
            
            egg_tile->start_simulation();
        }

        give_tile_semaphore();
    }
}


void SimulationController::start_ant_simulation() {
    /* create n ants initally */
    for (int i = 0; i < SIM_STARTING_ANT_COUNT; i++) {
        uint16_t index = esp_random() % main_tile->get_tile_count();
        TileElement *tile = main_tile->get_tile(index);

        AntTile *ant_tile = new AntTile(this, tile);

        main_tile->set_tile_value(ant_tile, ETileType::ANT, index);
        main_tile->draw_tile(index);
    
        ant_tile->start_simulation();
    }

    /* create a queen ant */
    uint16_t index = esp_random() % main_tile->get_tile_count();
    TileElement *tile = main_tile->get_tile(index);

    QueenAntTile *queen_ant_tile = new QueenAntTile(this, tile);

    main_tile->set_tile_value(queen_ant_tile, ETileType::QUEEN_ANT, index);
    main_tile->draw_tile(index);

    queen_ant_tile->start_simulation();

    /* randomly generate food */
    xTaskCreate(food_task_fn, "FoodGeneration", 2048, this, 10, NULL);
}


BaseType_t SimulationController::take_tile_semaphore() {
    return xSemaphoreTake(tile_semaphore, portMAX_DELAY) == pdTRUE;
}


void SimulationController::give_tile_semaphore() {
    xSemaphoreGive(tile_semaphore);
}


SimulationController::SimulationController(ETileLayoutType layout) {
    main_tile = new Tile();
    main_tile->init_tiles(layout);

    tile_semaphore = xSemaphoreCreateMutex();

    /* create the food probability table */
    std::vector<std::tuple<float, uint8_t>> dist = {};
    dist.push_back(std::make_tuple(0.35, 1));
    dist.push_back(std::make_tuple(0.4, 2));
    dist.push_back(std::make_tuple(0.15, 3));
    dist.push_back(std::make_tuple(0.05, 4));
    dist.push_back(std::make_tuple(0.05, 5));

    food_probability = new ProbabilityTable(dist);

    /* create the egg probaility table */
    dist = {};
    dist.push_back(std::make_tuple(0.915, 1));
    dist.push_back(std::make_tuple(0.08, 2));
    dist.push_back(std::make_tuple(0.005, 3));

    egg_count_probability = new ProbabilityTable(dist);
}