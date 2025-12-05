#include <iostream>
#include <format>

#include "Map.hpp"
#include "handle_input.cpp"

#pragma once

class Settings{
    private:
        static constexpr int map_size_x_default = 256;
        static constexpr int map_size_y_default=256;
        static constexpr int height_range_default=256;
        static constexpr int seed_default=1234;
        static constexpr int init_generation_mode_default=0;
        static constexpr double stddev_default=25.0;
        static constexpr double blend_default=0.7;
        static const std::string image_name_default;

        int map_size_x=256;
        int map_size_y=256;
        int height_range=256;
        int seed=1234;
        int init_generation_mode=0;
        double stddev=25.0;
        double blend=0.7;
        std::string image_name="image.ppm";

        void set_map_size();
        void set_height_range();
        void set_seed();
        void set_standart_deviation();
        void set_blend();
        void set_image_name();

    public:

        Settings();
        ~Settings();
    
        void set_map();

        Map* return_map();

};
