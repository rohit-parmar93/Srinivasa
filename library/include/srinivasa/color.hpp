#pragma once
#include <string>

namespace srn{
    class Color{
        double r = 0.0,g = 0.0,b = 0.0,a = 1;
        static double clamp(double val, const std::string& name);
        static constexpr double warningThreshold = 0.1;     
        
        public:
            Color() = default;
            Color(double rI, double gI, double bI, double aI = 1.0);

            void update(double rI, double gI, double bI, double aI);
            void update(double rI, double gI, double bI);
            void update(Color c);
            double getR() const;
            double getG() const;
            double getB() const;
            double getA() const;
    };
}