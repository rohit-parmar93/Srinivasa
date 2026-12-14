#pragma once
#include <stdexcept>

namespace srn{
    class Color{
        double r = 1,g = 1,b = 1,a = 1;
        static double clamp(double val);
        static constexpr double warningThreshold = 0.5;     
        
        public:
            Color() = default;
            Color(double rI, double gI, double bI, double aI);

            void update(double rI, double gI, double bI, double aI);
            void update(Color c);
            double getR() const;
            double getG() const;
            double getB() const;
            double getA() const;
    };
}