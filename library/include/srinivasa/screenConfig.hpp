#pragma once
#include <string>

namespace srn{
    class screenConfig{
        int width = 500,height = 500;
        double scale = 1.00;

        static int checkSize(int val, const std::string& type);
        static double checkScale(double val);

        public:
            screenConfig() = default;
            screenConfig(int width, int height, double scale = 1.0);
            int getWidth() const;
            int getHeight() const;
            double getScale() const;

            void updateScale(double scaleI);
    };
}