#include <stdexcept>
#include <cmath>
#include "srinivasa/animator.hpp"
#include "srinivasa/interPolation.hpp"
#include "srinivasa/color.hpp"

template<typename T>
srn::animator<T>::animator(const T& startI, const T& endI, double durationI) : start(startI), end(endI), duration(durationI){
    if(!std::isfinite(durationI) || durationI <= 0){
        throw std::invalid_argument("Invalid duration given\n");
    }
}

template<typename T>
T srn::animator<T>::getState(double elapsed) const{
    double progress = elapsed/duration;

    return srn::linear_interpolation(start, end, progress);
}

template<typename T>
double srn::animator<T>::getDuration() const { return duration; }

template class srn::animator<double>;
template class srn::animator<srn::Color>;