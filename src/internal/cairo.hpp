#pragma once
#include <string>
#include "srinivasa/color.hpp"
#include <cairo/cairo.h>

namespace srn{
    class CairoSurface{
        cairo_surface_t* surface = nullptr;
        cairo_t* cr = nullptr;
        
        bool cairoWorks = false;
        void clearCairo();

        public:
            CairoSurface() = default;
            CairoSurface(int width,int height,Color color);

            CairoSurface(const CairoSurface&) = delete;
            CairoSurface& operator=(const CairoSurface&) = delete;

            bool surfaceReady();

            bool toPng(std::string fileName);
            bool paintSurface(Color color);

            unsigned char* getPixels();
            int getStride();

            void stop();

            ~CairoSurface();
    };
}