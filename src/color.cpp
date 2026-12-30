#include "srinivasa/color.hpp"
#include <iostream>
#include <cmath>
#include <stdexcept>

double srn::Color::clamp(double val, const std::string& name){
    if(!std::isfinite(val)){
        throw std::invalid_argument("Non finite " + name + " value given");
    }

    if(val < 0){
        if(val < 0-warningThreshold) std::cerr<<"Clamping "<<name<<" to 0, given "<<val<<"\n";
        return 0.0;
    }

    if(val > 1){
        if(val > 1+warningThreshold)  std::cerr<<"Clamping "<<name<<" to 1, given "<<val<<"\n";
        return 1.0;
    }
    
    return val;
}

srn::Color::Color(double rI, double gI, double bI, double aI) : r(clamp(rI, "red")), g(clamp(gI, "green")), b(clamp(bI, "blue")), a(clamp(aI, "opacity")) {}

void srn::Color::update(Color c){
    *this = c;
}

void srn::Color::update(double rI, double gI, double bI, double aI){
    *this = Color(rI,gI,bI,aI);
}

void srn::Color::update(double rI, double gI, double bI){
    update(rI,gI,bI,a);
}

double srn::Color::getR() const { return r;}
double srn::Color::getG() const { return g;}
double srn::Color::getB() const { return b;}
double srn::Color::getA() const { return a;}