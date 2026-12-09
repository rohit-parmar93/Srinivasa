#include "srinivasa/coordinates.hpp"
#include <cmath>
#include <stdexcept>

srn::Point::Point(double xI,double yI){
    if(!std::isfinite(xI) || !std::isfinite(yI)){
        throw std::invalid_argument("invalid coordinates given\n");
    }
    x = xI;
    y = yI;
}

srn::PixelPoint::PixelPoint(double xI,double yI){
    if(!std::isfinite(xI) || !std::isfinite(yI)){
        throw std::invalid_argument("invalid coordinates given\n");
    }
    x = xI;
    y = yI;
}