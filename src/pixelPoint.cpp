#include "srinivasa/pixelPoint.hpp"
#include <cmath>
#include <stdexcept>

void srn::PixelPoint::validate(double xI,double yI){
    if(!std::isfinite(xI)){
        throw std::invalid_argument("invalid x coordinate of given pixelPoint\n");
    }
    if(!std::isfinite(yI)){
        throw std::invalid_argument("invalid y coordinate of given pixelPoint\n");
    }
}

srn::PixelPoint::PixelPoint(double xI,double yI){
    validate(xI,yI);
    x = xI;
    y = yI;
}

void srn::PixelPoint::update(double xI, double yI){
    validate(xI,yI);

    x = xI;
    y = yI;
}

double srn::PixelPoint::getX() const{ return x;}
double srn::PixelPoint::getY() const { return y;}