#include "Map.hpp"

double Map::calculate_avg(int x, int y){
    bool left = x > 0;
    bool right = x < map_size_x-1;

    bool bottom = y > 0;
    bool top = y < map_size_y-1;

    double sum = heights[x][y];;
    int cnt = 1;

    if(left){
        sum += heights[x-1][y];
        cnt++;
    }
    if(right){
        sum += heights[x+1][y];
        cnt++;
    }
    if(top){
        sum += heights[x][y+1];
        cnt++;
    }
    if(bottom){
        sum += heights[x][y-1];
        cnt++;
    }
    if(left&&bottom){
        sum += heights[x-1][y-1];
        cnt++;
    }
    if(left&&top){
        sum += heights[x-1][y+1];
        cnt++;
    }
    if(right&&bottom){
        sum += heights[x+1][y-1];
        cnt++;
    }
    if(right&&top){
        sum += heights[x+1][y+1];
        cnt++;
    }

    return sum/cnt;
}

Map::Map(int msx, int msy, int hr, double dev, double blnd, std::string img_name)
{
    map_size_x=msx;
    map_size_y=msy;
    heights = std::vector<std::vector<int>>(map_size_x, std::vector<int>(map_size_y));

    height_range=hr;
    stddev=dev;
    blend=blnd;

    image_name = img_name;
}

Map::~Map(){}

void Map::add_island(int x, int y, int w, int l, int height)//add check
{
    for(int i = x; i < x+w; i++){
        for(int k = y; k < y+l; k++){
            heights[i][k] = height;
        }
    }
}

void Map::make_plain_field(int height)
{
    if(height > height_range) throw std::out_of_range("Entered height is out of the height range");
    
    for(int i = 0; i < map_size_x; i++){
        for(int k = 0; k < map_size_y; k++){
            heights[i][k] = height;
        }
    }
}

void Map::generate_image()
{
    image.open(image_name);
    image<<"P3"<<std::endl<<map_size_x<<" "<<map_size_y<<std::endl<<height_range<<std::endl;
    for(int i = 0; i < map_size_x; i++){
        for(int k = 0; k < map_size_y; k++){
            if(heights[i][k] >= height_range/5*3){
                image<<0<<" "<<heights[i][k]<<" "<<0<<std::endl;
            }
            else if(heights[i][k] >= height_range/5*2){
                image<<heights[i][k]<<" "<<heights[i][k]<<" "<<0<<std::endl;
            }
            else{
                image<<0<<" "<<heights[i][k]<<" "<<heights[i][k]*5/2<<std::endl;
            }
        }
    }
    image.close();
}

void Map::apply_grf(int n){ // add check

    std::normal_distribution distribution{0.0, stddev};

    double new_height, new_height_normalized;
    for(int j = 0; j < n; j++){
        for(int i = 0; i < map_size_x; i++){
            for(int k = 0; k < map_size_y; k++){
                new_height = calculate_avg(i, k) + distribution(generator);
                new_height_normalized =  std::lround(blend*new_height + (1 - blend) * heights[i][k]);
                if(new_height_normalized > height_range) new_height_normalized = height_range;
                if(new_height_normalized < 0) new_height_normalized = 0;
                heights[i][k] = new_height_normalized;

            }
        }
    }
}
