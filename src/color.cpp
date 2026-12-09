#include "srinivasa/color.hpp"
#include <iostream>
#include <cmath>

srn::Color::Color(double rI,double gI,double bI,double aI){
    r = clamp(rI);
    g = clamp(gI);
    b = clamp(bI);
    a = clamp(aI);
}

double srn::Color::clamp(double& val){
    if(!std::isfinite(val)){
        throw std::invalid_argument("Invalid value of color given\n");
    }
    if(val<0-error){
        std::cerr<<"Invalid color value clamping to 0, given val"<<val<<"\n";
        return 0.0;
    }

    if(val<0) return 0.0;

    if(val > 1+error){
        std::cerr<<"Invalid color value clamping to 1, given val"<<val<<"\n";
        return 1;
    }
    
    if(val>1) return 1;

    return val;
}