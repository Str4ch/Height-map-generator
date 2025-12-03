#include "Generator.hpp"

void Generator::generator_loop()
{
    std::cout<<"Now you are in generation mode!"<<std::endl;
    int option =-1;
    std::string option_select = 
        "Select an option:\n" \
        "0. Quit\n" \
        "1. Make plain field\n" \
        "2. Set random height for each point\n" \
        "3. Add island(s)\n" \
        "4. Apply Gaussian random field\n" \
        "5. Apply Perlin noise\n" \
        "6. Print map in the console\n" \
        "7. Generate ppm image\n" \
        "8. Convert ppm to png\n";
    while (true)
    {
        std::cout<<std::flush;
        option = mg::handle_input(option, -1, option_select);
        switch (option)
        {
            case 0:
                return ;
            case 1:
                make_plain_field();
                break;
            case 2: // TODO  "2. Set random height for each point\n" 
                /* code */
                break;
            case 3:
                add_island();
                break;
            case 4:
                apply_grf();
                break;
            case 5:
                /* code */
                break;
            case 6:
                /* code */
                break;
            case 7:
                generate_image_ppm();
                break;
            case 8:
                convert_image();
                break;
            default:
                std::cout<<"There is no such option"<<std::endl;
                break;
        }
    }
    
}

void Generator::generate_image_ppm()
{
    std::cout<<"Generating image..."<<std::endl;
    map->generate_image();
    std::cout<<"Image generated successful"<<std::endl;
}

void Generator::convert_image(){
    std::cout<<"Convering..."<<std::endl; //TODO
}

void Generator::make_plain_field(){
    int field_height = mg::handle_input(field_height, 128, "Enter field map height(128 by default)");
    map->make_plain_field(field_height);
}
void Generator::add_island(){
    int x = mg::handle_input(x, 0, "Enter island's position x");
    int y = mg::handle_input(y, 0, "Enter island's position y");
    int w = mg::handle_input(w, 1, "Enter island's width");
    int l = mg::handle_input(l, 1, "Enter island's length");
    int h = mg::handle_input(h, 0, "Enter island's height");
    map->add_island(x, y, w, l, h);
}

void Generator::apply_grf(){
    int repetitions = mg::handle_input(repetitions, 0, "Enter the number of repetitions of the algorithm");
    map->apply_grf(repetitions);
}

Generator::Generator(Map* map)
{
    this->map = map;
}

Generator::~Generator(){}
