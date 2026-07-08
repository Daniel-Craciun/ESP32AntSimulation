#pragma once

#include <stdint.h>

enum EAntType {
    NORMAL = 0,
    QUEEN = 1
};

class AntObject {
    public:
        virtual ~AntObject() = default;

        virtual void start_breeding(AntObject *ant_to_breed) = 0;
        virtual void end_breeding(AntObject *ant_to_breed) = 0;
        
        virtual void apply_saturated_color() = 0;
        virtual void apply_healthy_color() = 0;
        virtual void apply_breeding_color() = 0;
        virtual void apply_food_donating_color() = 0;

        virtual int32_t get_ms_breed_delay() = 0;
        virtual void set_ms_breed_delay(int32_t ms_delay) = 0;

        virtual bool can_ant_breed() = 0;

        virtual bool get_is_busy() = 0;
        virtual void set_is_busy(bool busy) = 0;
        
        virtual uint8_t get_food_level() = 0;
        virtual void set_food_level(uint8_t level) = 0;

        virtual void draw() = 0;

        virtual void start_simulation() = 0;

        virtual EAntType get_type() = 0;
};