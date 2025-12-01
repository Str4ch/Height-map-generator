#include <typeinfo>
#include <iostream>

#include "Map.hpp"

#pragma once

class Settings{
    private:
        int map_size_x=256;
        int map_size_y=256;
        int height_range=256;
        int seed=1234;
        int init_generation_mode=0;
        double stddev=25.0;
        double blend=0.7;
        std::string image_name="image.ppm";

        void set_map_size(int x, int y);
        void set_height_range(int h);
        void set_seed(int s);
        void set_init_generation_mode(int m);
        void set_standart_deviation(double dev);
        void set_blend(double blnd);
        void set_image_name(std::string img_name);


        template<typename T>
        T handle_input(T var, T default_value, std::string output);
    public:

        Settings();
        ~Settings();
    
        void set_map_size();
        void set_height_range();
        void set_seed();
        void set_init_generation_mode();
        void set_standart_deviation();
        void set_blend();
        void set_image_name();

        Map* return_map();

};
