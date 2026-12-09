#pragma once

namespace srn{
    struct Point{
        double x = 0,y = 0;
        Point() = default;
        Point(double x,double y);
    };

    struct PixelPoint{
        double x = 0,y = 0;
        PixelPoint() = default;
        PixelPoint(double x,double y);
    };
}