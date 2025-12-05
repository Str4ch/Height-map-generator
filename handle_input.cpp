#include <iostream>
#include <string>

#pragma once

namespace mg{
    template<typename T>
    void handle_input(T& var, T default_value, std::string output){
        T input;
        while(std::cout<<output<<" (Required type is: "<<typeid(input).name()<<"): " && !(std::cin>>input)){ //TODO: fix required type
            if (std::cin.peek() == '\n') {
                var = default_value;
                return;
            }
            std::cin.clear();
            std::cin.ignore();
            std::cout<<"Error: bad input"<<std::endl;
        }
        var = input;
    }
}