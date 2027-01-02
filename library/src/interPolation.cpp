#include "srinivasa/interPolation.hpp"

double srn::clamp_progress(double progress){
    if(progress > 1.0) progress = 1.0;
    if(progress < 0.0) progress = 0.0;

    return progress;
}

double srn::linear_interpolation(double start, double end, double progress){
    
    progress = clamp_progress(progress);

    return start + (end-start) * progress;
}

srn::Color srn::linear_interpolation(const srn::Color& start, const srn::Color& end, double progress){

    progress = clamp_progress(progress);

    return srn::Color(
        start.getR() + (end.getR() - start.getR()) * progress,
        start.getG() + (end.getG() - start.getG()) * progress,
        start.getB() + (end.getB() - start.getB()) * progress,
        start.getA() + (end.getA() - start.getA()) * progress
    );
}