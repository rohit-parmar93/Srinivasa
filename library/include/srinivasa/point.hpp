#pragma once

namespace srn{
    class Point{
        double x = 0,y = 0;
        static void validate(double xI, double yI);

        public:
            Point() = default;
            Point(double x, double y);
            double getX() const;
            double getY() const;
            void update(double xI, double yI);
    };
}