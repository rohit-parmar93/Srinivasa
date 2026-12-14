#include "srinivasa/color.hpp"
#include <iostream>
#include <cmath>

double srn::Color::clamp(double val){
    if(!std::isfinite(val)){
        throw std::invalid_argument("Invalid value of color given\n");
    }
    if(val < 0){
        if(val < 0-warningThreshold) std::cerr<<"Invalid color value clamping to 0, given val"<<val<<"\n";
        return 0.0;
    }

    if(val > 1){
        if(val > 1+warningThreshold)  std::cerr<<"Invalid color value clamping to 1, given val"<<val<<"\n";
        return 1;
    }
    
    return val;
}

srn::Color::Color(double rI, double gI, double bI, double aI){
    r = clamp(rI);
    g = clamp(gI);
    b = clamp(bI);
    a = clamp(aI);
}

void srn::Color::update(Color c){
    r = clamp(c.getR());
    g = clamp(c.getG());
    b = clamp(c.getB());
    a = clamp(c.getA());
}

void srn::Color::update(double rI, double gI, double bI, double aI){
    r = clamp(rI);
    g = clamp(gI);
    b = clamp(bI);
    a = clamp(aI);
}

double srn::Color::getR() const { return r;}
double srn::Color::getG() const { return g;}
double srn::Color::getB() const { return b;}
double srn::Color::getA() const { return a;}