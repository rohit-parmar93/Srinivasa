#pragma once
#include "point.hpp"
#include "pixelPoint.hpp"
#include "color.hpp"
#include "screenConfig.hpp"
#include "animator.hpp"
#include <string>
#include <memory>

namespace srn{
    class Screen{
        struct Impl;
        std::unique_ptr<Impl> impl;

        public:
            Screen();
            Screen(screenConfig cfg, PixelPoint originI, Color colorI = Color());
            Screen(screenConfig cfg, Color colorI = Color());

            Screen(int wI, int hI, double scaleI, PixelPoint originI, Color colorI = Color());
            Screen(int wI, int hI, double scaleI, Color colorI = Color());
            Screen(int wI, int hI, Color colorI = Color());

            Screen(const Screen&) = delete;
            Screen& operator=(const Screen&) = delete;

            bool surfaceReady() const;

            void updateScale(double scaleI);

            void updateOrigin(PixelPoint OriginI);
            void updateOrigin(double xI, double yI);

            void updateColor(Color colorI);
            void updateColor(double r, double g, double b, double a = 1.0);

            Point toPoint(const PixelPoint &P) const;
            PixelPoint toPixel(const Point &P) const;

            bool play(const animator<Color>& animation, const std::string& windowTitle);
            bool save(const std::string& fileName) const;
            bool save(const std::string& fileName, const animator<Color>& animation, int fps = 60);

            ~Screen();
    };
}