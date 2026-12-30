#include "srinivasa/point.hpp"
#include <cmath>
#include <stdexcept>

void srn::Point::validate(double xI, double yI){
    if(!std::isfinite(xI)){
        throw std::invalid_argument("invalid x coordinate given(Point)\n");
    }
    if(!std::isfinite(yI)){
        throw std::invalid_argument("invalid y coordinate given(Point)\n");
    }
}

srn::Point::Point(double xI, double yI){
    validate(xI,yI);
    
    x = xI;
    y = yI;
}

void srn::Point::update(double xI, double yI){
    validate(xI,yI);

    x = xI;
    y = yI;
}

double srn::Point::getX() const{ return x;}
double srn::Point::getY() const { return y;}