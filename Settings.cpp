#include "Settings.hpp"

void Settings::set_map_size(int x, int y){
    map_size_x = x;
    map_size_y = y;
}

void Settings::set_height_range(int h){
    height_range = h;
}

void Settings::set_seed(int s){
    seed=s;
}

void Settings::set_init_generation_mode(int m){
    init_generation_mode = m;
}

void Settings::set_standart_deviation(double dev){
    stddev = dev;
}

void Settings::set_blend(double blnd){
    blend = blnd;
}

void Settings::set_image_name(std::string img_name)
{
    image_name = img_name;
}

template<typename T>
T Settings::handle_input(T var, T default_value, std::string output){
    T input;
    while(std::cout<<output<<" (Required type is: "<<typeid(input).name()<<"): " && !(std::cin>>input)){
        if (std::cin.peek() == '\n') return default_value;
        std::cin.clear();
        std::cin.ignore();
        std::cout<<"Error: bad input"<<std::endl;
    }
    return input;
}

Settings::Settings()
{
}

Settings::~Settings()
{
}

void Settings::set_map_size()
{
    while(true){
        try{
            int x, y;
            x = handle_input(x, map_size_x, std::string("Enter map width(256 by default)"));
            if( x <= 0) throw std::length_error("map width can't be less than or equal to 0");
            y = handle_input(y, map_size_y, std::string("Enter map height(256 by default)"));
            if( y <= 0) throw std::length_error("map height can't be less than or equal to 0");
            set_map_size(x, y);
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
            int h = handle_input(h, height_range, std::string("Enter map height range( 0 - x )(256 by default)"));
            if( h <= 0) throw std::out_of_range("height range can't be less than or equal to 0");
            set_height_range(h);
            return ;
        }catch(std::exception& e){
            std::cout<<"Error while setting height range: "<<e.what()<<std::endl;
        }
    }
}

void Settings::set_seed()
{
    int s = handle_input(s, seed, std::string("Enter seed for pseudo random number generator(1234 by default)"));
    set_seed(s);
}

void Settings::set_init_generation_mode()
{
    int i = handle_input(i, init_generation_mode, std::string("Enter seed for pseudo random number generator(0 by default)"));
}

void Settings::set_standart_deviation()
{
    double dev = handle_input(dev, stddev, std::string("Enter standart deviation"));

    set_standart_deviation(dev);
}

void Settings::set_blend()
{
    while(true){
        try{
            double blnd = handle_input(blnd, blend, std::string("Enter blend(0.0 - 1.0)"));
            if( blnd <= 0.0 || blnd >= 1.0) throw std::out_of_range("entered blend is out of the range (0.0, 1.0)");
            set_blend(blnd);
            return ;
        }catch(std::exception& e){
            std::cout<<"Error while setting blend: "<<e.what()<<std::endl;
        }
    }

}

void Settings::set_image_name()
{
    std::string img_name = handle_input(img_name, image_name, std::string("Enter image name(image.ppm by default)"));
    set_image_name(img_name);
}

Map *Settings::return_map()//add map init generation
{
    return new Map(map_size_x, map_size_y, height_range, stddev, blend, image_name);
}
