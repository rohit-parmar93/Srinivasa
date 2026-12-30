#pragma once
#include <string>
#include "srinivasa/color.hpp"
#include <cairo/cairo.h>

namespace srn{
    class CairoSurface{
        cairo_surface_t* surface = nullptr;
        cairo_t* cr = nullptr;
        
        bool isReady = false;
        void clearCairo();

        public:
            CairoSurface() = default;
            CairoSurface(int width, int height, Color color);

            CairoSurface(const CairoSurface&) = delete;
            CairoSurface& operator=(const CairoSurface&) = delete;

            bool surfaceReady() const;

            bool toPng(std::string fileName) const;
            bool paintSurface(Color color) const;

            unsigned char* getPixels() const;
            int getStride() const;

            int getWidth() const;
            int getHeight() const;

            bool stop() const;

            ~CairoSurface();
    };
}