#pragma once
#include "sdl.hpp"
#include "cairo.hpp"
#include "srinivasa/color.hpp"
#include <string>

namespace srn{
    class Renderer{
        srn::CairoSurface cairo;
        srn::SdlWindow sdl;

        public:
            Renderer(int width,int height, Color c);
            bool surfaceReady();
            bool updateColor(Color c);
            bool show(std::string windowtitle);
            bool toPNG(std::string fileName);
    };
}