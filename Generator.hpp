#include <iostream>
#include <fstream>

#include "Map.hpp"
#include "handle_input.cpp"
 
class Generator{
    Map* map;
    
    std::string img_name;
    std::ofstream img;

    void generate_image_ppm();
    void convert_image();
    
    void make_plain_field();
    void add_island();
    void apply_grf();
    public:
        Generator(Map* map);
        ~Generator();
        void generator_loop();

};