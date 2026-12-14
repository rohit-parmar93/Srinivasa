#include "srinivasa/screenConfig.hpp"
#include <stdexcept>
#include <cmath>
#include <string>

int srn::screenConfig::checkSize(int val,std::string type){
    if(val < 1){
        throw std::invalid_argument(type + " must be 1 or greater than 1, given " + std::to_string(val));
    }

    return val;
}

double srn::screenConfig::checkScale(double val){
    if(!std::isfinite(val)){
        throw std::invalid_argument("invalid scale : a scale can't be NAN or INFINITY");
    }
    if(val <= 0){
        throw std::invalid_argument("scale must be greater than 0, given " + std::to_string(val));
    }

    return val;
}

srn::screenConfig::screenConfig(int width,int height):width(checkSize(width,"width")),height(checkSize(height,"height")){}

srn::screenConfig::screenConfig(int width,int height,double scale):width(checkSize(width,"width")),height(checkSize(height,"height")),scale(checkScale(scale)){}

int srn::screenConfig::getWidth() const{
    return width;
}

int srn::screenConfig::getHeight() const {
    return height;
}

double srn::screenConfig::getScale() const{
    return scale;
}

void srn::screenConfig::updateScale(double scaleI){
    scale = checkScale(scaleI);
}