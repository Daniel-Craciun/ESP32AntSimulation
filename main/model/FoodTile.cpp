#include "FoodTile.h"
#include "LED_controller.h"

FoodTile::FoodTile(TileElement *parent) {
    this->parent = parent;
}

void FoodTile::draw() {
    led_controller->set_pixel(parent->get_id(), 0, 255, 0, 10);
    led_controller->refresh_strip();
}