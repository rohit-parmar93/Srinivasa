#pragma once
#include "coordinates.hpp"
#include "color.hpp"
#include <string>
#include <memory>

namespace srn{
    class Screen{
        struct Impl;
        std::unique_ptr<Impl> impl;

        public:
            Screen();
            Screen(int wI, int hI, PixelPoint originI, double scaleI, Color colorI);
            Screen(int wI, int hI);

            Screen(const Screen&) = delete;
            Screen& operator=(const Screen&) = delete;

            void updateScale(double scaleI);
            void updateOrigin(PixelPoint OriginI);
            void updateColor(Color colorI);

            Point toPoint(PixelPoint P);
            PixelPoint toPixel(Point P);
            // void add(Object* obj);
            void show(std::string windowTitle);
            void save(std::string fileName);

            ~Screen();
    };
}