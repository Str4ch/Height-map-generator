#include "Settings.hpp"

const std::string Settings::image_name_default="image.ppm";

Settings::Settings(){}

Settings::~Settings(){}

void Settings::set_map_size()
{
    while(true){
        try{
            mg::handle_input(map_size_x, map_size_x_default, std::format("Enter map width({} by default)", map_size_x_default));
            if( map_size_x <= 0) throw std::length_error("map width can't be less than or equal to 0");
            mg::handle_input(map_size_y, map_size_y_default, std::format("Enter map height({} by default)", map_size_y_default));
            if( map_size_y <= 0) throw std::length_error("map height can't be less than or equal to 0");

            return ;
        } catch(std::exception& e){
            std::cout<<"Error while setting map size: "<<e.what()<<std::endl;
        }
    }
}

void Settings::set_height_range()
{
    while(true){
        try{
            mg::handle_input(height_range, height_range_default, std::format("Enter map height range( 0 - x )({} by default)", height_range_default));
            if( height_range <= 0) throw std::out_of_range("height range can't be less than or equal to 0");
            return ;
        }catch(std::exception& e){
            std::cout<<"Error while setting height range: "<<e.what()<<std::endl;
        }
    }
}

void Settings::set_seed()
{
    mg::handle_input(seed, seed_default, std::format("Enter seed for pseudo random number generator({} by default)", seed_default));
}

void Settings::set_standart_deviation()
{
    mg::handle_input(stddev, stddev_default, std::format("Enter standart deviation({} by default)", stddev_default));
}

void Settings::set_blend()
{
    while(true){
        try{
            mg::handle_input(blend, blend_default, std::format("Enter blend(0.0 - 1.0)({} by default)", blend_default));
            if( blend <= 0.0 || blend >= 1.0) throw std::out_of_range("entered blend is out of the range (0.0, 1.0)");
            return ;
        }catch(std::exception& e){
            std::cout<<"Error while setting blend: "<<e.what()<<std::endl;
        }
    }

}

void Settings::set_image_name()
{
    mg::handle_input(image_name, image_name_default, std::format("Enter image name({} by default)", image_name_default));
}

Map *Settings::return_map()
{
    return new Map(map_size_x, map_size_y, height_range, stddev, blend, image_name);
}

void Settings::set_map(){
    set_map_size();
    set_height_range();
    set_seed();
    set_standart_deviation();
    set_blend();
    set_image_name();
}