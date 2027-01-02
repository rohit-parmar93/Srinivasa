#pragma once
#include "color.hpp"

namespace srn{
    double clamp_progress(double progress);
    double linear_interpolation(double start, double end, double progress);
    Color linear_interpolation(const Color& start, const Color& end, double progress);
}