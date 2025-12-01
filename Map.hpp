#include <vector>
#include <fstream>
#include <random>
#include <string>

#pragma once 

class Map{
    private:
        std::vector<std::vector<int>> heights;
        std::ofstream image;
        std::string image_name;

        std::mt19937 generator;
        // std::normal_distribution distribution;

        int map_size_x;
        int map_size_y;
        int height_range;
        double stddev;
        double blend;

        double calculate_avg(int x, int y);
    public:
        Map(int msx, int msy, int hr, double dev, double blnd, std::string img_name);
        ~Map();

        void add_island(int x, int y, int w, int l, int height);
        void make_plain_field(int height);

        void generate_image();
        void apply_grf(int n);

        /*std::vector<int> operator[](int i){
            return heights[i];
        }*/



};