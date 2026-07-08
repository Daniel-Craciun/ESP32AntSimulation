#include "AntTile.h"
#include "QueenAntTile.h"
#include "LED_controller.h"
#include "esp_random.h"
#include "esp_log.h"
#include "Tile.h"
#include <cmath>
#include "AntUtils.h"
#include "simConfig.h"

QueenAntTile::QueenAntTile(SimulationController *sim_controller, TileElement *parent) {
    this->sim_controller = sim_controller;
    this->parent = parent;
    this->is_busy = false;
    this->can_breed = false;
    this->food_level = (uint8_t)roundf((float)QUEEN_ANT_MAX_FOOD_LEVEL * 0.7f);
    this->ms_breed_delay = QUEEN_ANT_MS_BREED_DELAY_TIME;

    apply_healthy_color();
}


void QueenAntTile::draw() {
    led_controller->set_pixel(parent->get_id(), color[0], color[1], color[2], 30);
    led_controller->refresh_strip();
}


void QueenAntTile::apply_saturated_color() {
    this->color[0] = 255;
    this->color[1] = 140;
    this->color[2] = 0;
}


void QueenAntTile::apply_healthy_color() {
    this->color[0] = 0;
    this->color[1] = 0;
    this->color[2] = 255;
}


void QueenAntTile::apply_breeding_color() {
    this->color[0] = 255;
    this->color[1] = 20;
    this->color[2] = 147;
}


void QueenAntTile::apply_food_donating_color() {
    this->color[0] = 0;
    this->color[1] = 50;
    this->color[2] = 0;
}


uint8_t QueenAntTile::get_food_level() {
    return food_level;
}


void QueenAntTile::set_food_level(uint8_t level) {
    if (level > QUEEN_ANT_MAX_FOOD_LEVEL) {
        level = QUEEN_ANT_MAX_FOOD_LEVEL;
    }

    food_level = level;
}


int32_t QueenAntTile::get_ms_breed_delay() {
    return ms_breed_delay;
}


void QueenAntTile::set_ms_breed_delay(int32_t ms_delay) {
    ms_breed_delay = ms_delay;
}


bool QueenAntTile::can_ant_breed() {
    return can_breed;
}


bool QueenAntTile::get_is_busy() {
    return is_busy;
}


void QueenAntTile::set_is_busy(bool busy) {
    is_busy = busy;
}


EAntType QueenAntTile::get_type() {
    return EAntType::QUEEN;
}


uint16_t QueenAntTile::get_next_tile(std::vector<uint16_t> neighbours) {
    /* get that tile with the random index */
    Tile *main_tile = parent->get_parent();

    std::vector<std::tuple<float, uint16_t>> positions;
    float distance_sum = 0;
    
    /* get food position */
    std::pair<float, uint16_t> closest_food_tile = main_tile->get_tile_closest_to(ETileType::FOOD, parent->get_id());

    if (std::get<1>(closest_food_tile) != UINT16_MAX) {
        /* get the food position */
        Vector2D *food_position = main_tile->get_tile(std::get<1>(closest_food_tile))->get_position();

        /* compute food distance distribution */
        std::vector<std::tuple<float, uint16_t>> food_positions = AntUtils::compute_distance_positions(
            food_position, main_tile, neighbours, &distance_sum, ANT_FOOD_SKEW_MIN
        );

        positions = AntUtils::combine_distance_positions(positions, food_positions);
    }

    if (positions.size() == 0) {
        uint8_t random_index = esp_random() % neighbours.size();
        return neighbours[random_index];
    }

    /* sample the distribution */
    return AntUtils::sample_distance_distribution(positions, &distance_sum);
}


bool QueenAntTile::move_to_new_tile() {
    if (sim_controller->take_tile_semaphore()) {
        /* pick a random tile to move to */
        std::vector<uint16_t> neighbours = parent->get_neighbouring_tiles();

        if (neighbours.size() == 0) {
            sim_controller->give_tile_semaphore();
            return false;
        }

        uint16_t tile_index = get_next_tile(neighbours);

        /* get that tile with the random index */
        Tile *main_tile = parent->get_parent();
        TileElement *new_tile = main_tile->get_tile(tile_index);

        /* test if we are moving to a food tile */
        bool is_food = new_tile->get_type() == ETileType::FOOD;

        /* only move to this tile if it has food or if its unoccupied by anything else */
        if (is_food || !new_tile->is_tile_occupied()) {
            if (is_food) {
                set_food_level(food_level + QUEEN_ANT_FOOD_LEVEL_INC);
            }

            /* remove from current tile */
            parent->set_value(NULL, ETileType::NONE);
            parent->draw();

            /* move to new tile */
            parent = new_tile;
            parent->set_value(this, ETileType::QUEEN_ANT);
            parent->draw();

            sim_controller->give_tile_semaphore();

            return true;
        }

        sim_controller->give_tile_semaphore();
    }

    return false;
}


void QueenAntTile::start_breeding(AntObject *ant_to_breed) {
    is_busy = true;
    ant_to_breed->set_is_busy(true);

    uint16_t count = 0;

    while (count <= QUEEN_ANT_MS_BREED_DURATION) {
        /* apply breeding color */
        apply_breeding_color();
        ant_to_breed->apply_breeding_color();
        draw();
        ant_to_breed->draw();

        count += QUEEN_ANT_MS_BREED_LED_FLICKER;
        vTaskDelay(pdMS_TO_TICKS(QUEEN_ANT_MS_BREED_LED_FLICKER));

        /* apply default color */
        apply_healthy_color();
        ant_to_breed->apply_healthy_color();
        draw();
        ant_to_breed->draw();

        count += QUEEN_ANT_MS_BREED_LED_FLICKER;
        vTaskDelay(pdMS_TO_TICKS(QUEEN_ANT_MS_BREED_LED_FLICKER));
    }
}


void QueenAntTile::end_breeding(AntObject *ant_to_breed) {
    is_busy = false;
    ant_to_breed->set_is_busy(false);

    ms_breed_delay = QUEEN_ANT_MS_BREED_DELAY_TIME;
    ant_to_breed->set_ms_breed_delay(QUEEN_ANT_MS_BREED_DELAY_TIME);

    food_level -= QUEEN_ANT_BREEDING_FOOD_COST;
    ant_to_breed->set_food_level(ant_to_breed->get_food_level() - QUEEN_ANT_BREEDING_FOOD_COST);
}


void QueenAntTile::_can_breed_task() {
    while (1) {
        /* don't do any actions while busy */
        if (is_busy) {
            taskYIELD();
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        if (ms_breed_delay > 0) {
            can_breed = false;
            ms_breed_delay -= 100;
        }
        else {
            can_breed = true;
        }
        
        taskYIELD();
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}


void QueenAntTile::_moving_task() {
    while (1) {
        /* don't do any actions while busy */
        if (is_busy) {
            taskYIELD();
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        if (food_level <= 0) {
            parent->set_value(NULL, ETileType::NONE);
            parent->draw();
            vTaskDelete(NULL);
        }

        if (!move_to_new_tile()) {
            taskYIELD();
            vTaskDelay(pdMS_TO_TICKS(100));
            continue;
        }

        food_level -= 1;

        if (food_level <= QUEEN_ANT_FOOD_SATURATED_LEVEL) {
            apply_saturated_color();
        }
        else {
            apply_healthy_color();
        }

        uint16_t delay = (esp_random() % QUEEN_ANT_MS_MOVE_DELAY_RANGE) + QUEEN_ANT_MS_MOVE_DELAY_MIN;
        taskYIELD();
        vTaskDelay(pdMS_TO_TICKS(delay));
    }
}


void queen_ant_move_task(void *arg) {
    QueenAntTile *tile = (QueenAntTile*)arg;
    tile->_moving_task();
}


void queen_ant_can_breed_task(void *arg) {
    QueenAntTile *tile = (QueenAntTile*)arg;
    tile->_can_breed_task();
}


void QueenAntTile::start_simulation() {
    xTaskCreate(queen_ant_move_task, "QueenAntTileMove", 4096, this, 10, NULL);
    xTaskCreate(queen_ant_can_breed_task, "QueenAntTileBreed", 1024, this, 10, NULL);
}