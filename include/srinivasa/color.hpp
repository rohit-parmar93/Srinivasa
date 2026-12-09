#pragma once

namespace srn{
    struct Color{
        double r = 1,g = 1,b = 1,a = 1;
        Color() = default;
        Color(double r,double g,double b,double a);

        private:
            double clamp(double& val);
            double error = 0.2;     
    };
}