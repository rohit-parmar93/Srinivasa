#pragma once

namespace srn{
    class PixelPoint{
        double x = 0,y = 0;
        static void validate(double xI, double yI);

        public:
            PixelPoint() = default;
            PixelPoint(double x, double y);
            double getX() const;
            double getY() const;
            void update(double xI, double yI);
    };
}