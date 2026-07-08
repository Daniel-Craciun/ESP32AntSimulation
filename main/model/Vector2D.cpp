#include "Vector2D.h"
#include <cmath>
#include "esp_log.h"

Vector2D::Vector2D() {
    x = 0;
    y = 0;
}

Vector2D::Vector2D(uint8_t in_x, uint8_t in_y) {
    x = in_x;
    y = in_y;
}

float Vector2D::distance_to(Vector2D *vec) {
    float x_sq_diff = (x - vec->x) * (x - vec->x);
    float y_sq_diff = (y - vec->y) * (y - vec->y);
    float dist = std::sqrtf(x_sq_diff + y_sq_diff);

    return dist;
}