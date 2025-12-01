#include <iostream>
#include <cmath>
#include <iomanip>
#include <random>
#include <fstream>

#include "Settings.hpp"
#include "Map.hpp"
 

int main()
{
    Settings settings;

    settings.set_map_size();
    settings.set_height_range();
    settings.set_seed();
    settings.set_standart_deviation();
    settings.set_blend();
    settings.set_image_name();
    //settings.set_init_generation_mode();


    Map* map = settings.return_map();

    int initial_map_height = 100;
    std::cout<<"Enter initial map height(128) by default): ";
    std::cin>>initial_map_height;


    map->make_plain_field(initial_map_height);

    //add islands 
    
    map->add_island(10, 10, 10, 10, 180);
    map->add_island(120, 120, 30, 30, 200);
    map->add_island(130, 130, 20, 20, 250);
    map->add_island(0, 130, 30, 40, 250);
    map->add_island(130, 20, 70, 24, 250);

    map->add_island(130, 130, 10, 10, 0);


    map->add_island(35, 40, 15, 70, 15);
    map->add_island(50, 50, 50, 15, 15);
    map->add_island(100, 0, 15, 50, 15);
    map->add_island(0, 100, 50, 15, 15);
    map->add_island(0, 115, 20, 120, 15);
    map->generate_image();
    
    //Gaus
    int repetitions;
    while(true){
        std::cout<<"Enter the number of repetitions of the algorithm: ";
        std::cin>>repetitions;
        std::cout<<std::endl;

        map->apply_grf(repetitions);
        map->generate_image();
    }
}
