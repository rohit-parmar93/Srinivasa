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
            bool paintSurface(Color c);

            bool toPNG(const std::string& fileName) const;
            bool toVideo(const std::string& frameDir, const std::string& outputName, int fps) const;

            bool openWindow(std::string title, int width, int height);
            bool isWindowOpen();
            double getElapsed() const;
            bool drawFrame(Color color);
            void waitFrame() const;
            void close();
    };
}