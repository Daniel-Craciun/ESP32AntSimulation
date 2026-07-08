#include "AntTile.h"
#include "QueenAntTile.h"
#include "LED_controller.h"
#include "esp_random.h"
#include "esp_log.h"
#include "Tile.h"
#include "AntUtils.h"
#include <cmath>
#include "simConfig.h"

AntTile::AntTile(SimulationController *sim_controller, TileElement *parent) {
    this->sim_controller = sim_controller;
    this->parent = parent;
    this->is_busy = false;
    this->can_breed = false;
    this->food_level = (uint8_t)(ANT_STARTING_FOOD_LEVEL);
    this->excess_food_level = 0;
    this->ms_breed_delay = ANT_MS_BREED_DELAY_TIME;

    apply_healthy_color();
}


void AntTile::draw() {
    led_controller->set_pixel(parent->get_id(), color[0], color[1], color[2], 10);
    led_controller->refresh_strip();
}


void AntTile::apply_saturated_color() {
    this->color[0] = 255;
    this->color[1] = 140;
    this->color[2] = 0;
}


void AntTile::apply_healthy_color() {
    this->color[0] = 255;
    this->color[1] = 0;
    this->color[2] = 0;
}


void AntTile::apply_breeding_color() {
    this->color[0] = 255;
    this->color[1] = 20;
    this->color[2] = 147;
}


void AntTile::apply_food_donating_color() {
    this->color[0] = 0;
    this->color[1] = 50;
    this->color[2] = 0;
}


uint8_t AntTile::get_food_level() {
    return food_level;
}


void AntTile::set_food_level(uint8_t level) {
    if (level > ANT_MAX_FOOD_LEVEL) {
        excess_food_level += (uint8_t)roundf((level - ANT_MAX_FOOD_LEVEL) / 2.0f);

        if (excess_food_level > ANT_MAX_EXCESS_FOOD_LEVEL) {
            excess_food_level = ANT_MAX_EXCESS_FOOD_LEVEL;
        } 

        level = ANT_MAX_FOOD_LEVEL;
    }

    food_level = level;
}


int32_t AntTile::get_ms_breed_delay() {
    return ms_breed_delay;
}


void AntTile::set_ms_breed_delay(int32_t ms_delay) {
    ms_breed_delay = ms_delay;
}


bool AntTile::can_ant_breed() {
    return can_breed;
}


bool AntTile::get_is_busy() {
    return is_busy;
}


void AntTile::set_is_busy(bool busy) {
    is_busy = busy;
}


EAntType AntTile::get_type() {
    return EAntType::NORMAL;
}


uint16_t AntTile::get_next_tile(std::vector<uint16_t> neighbours) {
    /* get that tile with the random index */
    Tile *main_tile = parent->get_parent();

    std::vector<std::tuple<float, uint16_t>> positions;
    float distance_sum = 0;
    
    /* get food position */
    std::pair<float, uint16_t> closest_food_tile = main_tile->get_tile_closest_to(ETileType::FOOD, parent->get_id());

    /* A measure of how hungry the ant is 
    (the lower the food level the bias to move towards food will increase) */
    float r = ((float)food_level / (float)ANT_MAX_FOOD_LEVEL);
    float food_skew = ANT_FOOD_SKEW_RANGE * std::sqrtf(r) + ANT_FOOD_SKEW_MIN;

    if (std::get<1>(closest_food_tile) != UINT16_MAX) {
        /* get the food position */
        Vector2D *food_position = main_tile->get_tile(std::get<1>(closest_food_tile))->get_position();

        /* compute food distance distribution */
        std::vector<std::tuple<float, uint16_t>> food_positions = AntUtils::compute_distance_positions(
            food_position, main_tile, neighbours, &distance_sum, food_skew
        );

        positions = AntUtils::combine_distance_positions(positions, food_positions);
    }

    /* get the queen position */
    std::pair<float, uint16_t> closest_queen_tile = main_tile->get_tile_closest_to(ETileType::QUEEN_ANT, parent->get_id());

    if (std::get<1>(closest_queen_tile) != UINT16_MAX) {
        Vector2D *queen_position = main_tile->get_tile(std::get<1>(closest_queen_tile))->get_position();
    
        /* compute queen distance distribution */
        std::vector<std::tuple<float, uint16_t>> queen_positions = AntUtils::compute_distance_positions(
            queen_position, main_tile, neighbours, &distance_sum, (ANT_FOOD_SKEW_MAX + ANT_FOOD_SKEW_MIN) - food_skew
        );

        positions = AntUtils::combine_distance_positions(positions, queen_positions);
    }

    if (positions.size() == 0 || distance_sum == 0) {
        uint8_t random_index = esp_random() % neighbours.size();
        return neighbours[random_index];
    }

    /* sample the distribution */
    return AntUtils::sample_distance_distribution(positions, &distance_sum);
}


bool AntTile::move_to_new_tile() {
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
                set_food_level(food_level + ANT_FOOD_LEVEL_INC);
            }

            /* remove from current tile */
            parent->set_value(NULL, ETileType::NONE);
            parent->draw();

            /* move to new tile */
            parent = new_tile;
            parent->set_value(this, ETileType::ANT);
            parent->draw();

            sim_controller->give_tile_semaphore();

            return true;
        }

        sim_controller->give_tile_semaphore();
    }

    return false;
}


void AntTile::start_breeding(AntObject *ant_to_breed) {
    is_busy = true;
    ant_to_breed->set_is_busy(true);

    uint16_t count = 0;

    while (count <= ANT_MS_BREED_DURATION) {
        /* apply breeding color */
        apply_breeding_color();
        ant_to_breed->apply_breeding_color();
        draw();
        ant_to_breed->draw();

        count += ANT_MS_BREED_LED_FLICKER;
        vTaskDelay(pdMS_TO_TICKS(ANT_MS_BREED_LED_FLICKER));

        /* apply default color */
        apply_healthy_color();
        ant_to_breed->apply_healthy_color();
        draw();
        ant_to_breed->draw();

        count += ANT_MS_BREED_LED_FLICKER;
        vTaskDelay(pdMS_TO_TICKS(ANT_MS_BREED_LED_FLICKER));
    }
}


void AntTile::end_breeding(AntObject *ant_to_breed) {
    is_busy = false;
    ant_to_breed->set_is_busy(false);

    ms_breed_delay = ANT_MS_BREED_DELAY_TIME;
    ant_to_breed->set_ms_breed_delay(ANT_MS_BREED_DELAY_TIME);

    food_level -= ANT_BREEDING_FOOD_COST;
    ant_to_breed->set_food_level(ant_to_breed->get_food_level() - ANT_BREEDING_FOOD_COST);
}


void AntTile::start_donating(AntObject *ant_to_donate) {
    is_busy = true;
    ant_to_donate->set_is_busy(true);

    uint16_t count = 0;

    while (count <= ANT_MS_DONATE_DURATION) {
        /* apply donating color */
        apply_food_donating_color();
        ant_to_donate->apply_food_donating_color();
        draw();
        ant_to_donate->draw();

        count += ANT_MS_DONATE_LED_FLICKER;
        vTaskDelay(pdMS_TO_TICKS(ANT_MS_DONATE_LED_FLICKER));

        /* apply default color */
        apply_healthy_color();
        ant_to_donate->apply_healthy_color();
        draw();
        ant_to_donate->draw();

        count += ANT_MS_DONATE_LED_FLICKER;
        vTaskDelay(pdMS_TO_TICKS(ANT_MS_DONATE_LED_FLICKER));
    }
}


void AntTile::end_donating(AntObject *ant_to_donate) {
    is_busy = false;
    ant_to_donate->set_is_busy(false);

    food_level -= 2;
    excess_food_level = std::max(excess_food_level - ANT_DONATE_FOOD_COST, 0);
    ant_to_donate->set_food_level(ant_to_donate->get_food_level() + ANT_DONATE_FOOD_COST);
}


bool AntTile::breed_with_worker() {
    if (sim_controller->take_tile_semaphore()) {
        /* find all adjacent ants */
        std::vector<uint16_t> neighbours = parent->get_neighbouring_tiles();
        std::vector<uint16_t> ant_tiles = parent->get_parent()->get_tiles_with_type(neighbours, ETileType::ANT);

        for (int i = 0; i < ant_tiles.size(); i++) {
            TileElement *tile_element = parent->get_parent()->get_tile(ant_tiles[i]);
            
            AntTile *ant_tile = (AntTile*)tile_element->get_value();
            
            if (!ant_tile->can_breed || ant_tile->is_busy) continue;
            if (ant_tile->food_level <= ANT_BREEDING_FOOD_COST) continue;

            sim_controller->give_tile_semaphore();

            /* start the breeding process */
            start_breeding(ant_tile);

            sim_controller->spawn_ant_egg(parent->get_id(), ANT_TO_ANT_BREED_QUEEN_CHANCE);
            vTaskDelay(pdMS_TO_TICKS(ANT_MS_BREEDING_LAG_TIME));

            end_breeding(ant_tile);

            return true;
        }

        sim_controller->give_tile_semaphore();
    }

    return false;
}


bool AntTile::breed_with_queen() {
    if (sim_controller->take_tile_semaphore()) {
        /* find all adjacent ants */
        std::vector<uint16_t> neighbours = parent->get_neighbouring_tiles();
        std::vector<uint16_t> ant_tiles = parent->get_parent()->get_tiles_with_type(neighbours, ETileType::QUEEN_ANT);

        for (int i = 0; i < ant_tiles.size(); i++) {
            TileElement *tile_element = parent->get_parent()->get_tile(ant_tiles[i]);
            QueenAntTile *ant_tile = (QueenAntTile*)tile_element->get_value();
            
            if (!ant_tile->can_ant_breed() || ant_tile->get_is_busy()) continue;
            if (ant_tile->get_food_level() <= ANT_BREEDING_FOOD_COST) continue;

            sim_controller->give_tile_semaphore();

            /* start the breeding process */
            start_breeding(ant_tile);

            sim_controller->spawn_ant_egg(ant_tiles[i], ANT_TO_QUEEN_BREED_QUEEN_CHANCE);
            vTaskDelay(pdMS_TO_TICKS(ANT_MS_BREEDING_LAG_TIME));

            end_breeding(ant_tile);

            return true;
        }

        sim_controller->give_tile_semaphore();
    }

    return false;
}


bool AntTile::attempt_to_breed() {
    if (food_level <= ANT_BREEDING_FOOD_COST || ms_breed_delay > 0) return false;

    bool status = false;

    /* 1 in n chance to breed with a queen */
    if (esp_random() % QUEEN_ANT_BREED_1_IN_CHANGE == 0) {
        status = breed_with_queen();
    }

    /* 1 in n chance to breed with a worker */
    if (!status && esp_random() % ANT_BREED_1_IN_CHANGE == 0) {
        return breed_with_worker();
    }

    return status;
}


bool AntTile::attempt_to_donate_food() {
    /* not a sufficient amount of excess food to donate */
    if (excess_food_level <= 0) return false;

    /* 1 in n chance to donate food */
    if ((esp_random() % ANT_FOOD_DONATE_1_IN_CHANGE) != 0) return false;
    
    if (sim_controller->take_tile_semaphore()) {
        /* find all adjacent ants */
        std::vector<uint16_t> neighbours = parent->get_neighbouring_tiles();
        std::vector<uint16_t> ant_tiles = parent->get_parent()->get_tiles_with_type(neighbours, ETileType::QUEEN_ANT);

        for (int i = 0; i < ant_tiles.size(); i++) {
            TileElement *tile_element = parent->get_parent()->get_tile(ant_tiles[i]);
            QueenAntTile *ant_tile = (QueenAntTile*)tile_element->get_value();
            
            if (ant_tile->get_is_busy()) continue;

            sim_controller->give_tile_semaphore();

            /* start the donating process */
            start_donating(ant_tile);
            end_donating(ant_tile);

            return true;
        }

        sim_controller->give_tile_semaphore();
    }

    return false;
}


void AntTile::_simulation_task() {
    while (1) {
        can_breed = false;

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

        /* Perform the actions in the following order:
           - Breed
           - Move (could eat)
           - Repeat
        */
        if (!attempt_to_breed() && !attempt_to_donate_food() && !move_to_new_tile()) {
            taskYIELD();
            vTaskDelay(pdMS_TO_TICKS(500));
            food_level -= 1;
            continue;
        }

        food_level -= 1;

        if (food_level <= ANT_FOOD_SATURATED_LEVEL) {
            apply_saturated_color();
        }
        else {
            apply_healthy_color();
        }

        /* set breeding status to true and compute the delay */
        uint16_t delay = (esp_random() % ANT_MS_MOVE_DELAY_RANGE) + ANT_MS_MOVE_DELAY_MIN;
        ms_breed_delay -= delay;

        if (ms_breed_delay <= 0) {
            can_breed = true;
        }

        taskYIELD();
        vTaskDelay(pdMS_TO_TICKS(delay));
    }
}


void ant_move_task(void *arg) {
    AntTile *tile = (AntTile*)arg;
    tile->_simulation_task();
}


void AntTile::start_simulation() {
    xTaskCreate(ant_move_task, "AntTile", 4096, this, 10, NULL);
}