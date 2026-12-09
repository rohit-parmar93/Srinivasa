#pragma once
#include <cairo/cairo.h>

namespace srn{
    class CairoSurface{
        cairo_surface_t* surface = nullptr;
        cairo_t* cr = nullptr;

        public:
            CairoSurface() = default;
            CairoSurface(cairo_surface_t* surfaceI,cairo_t* cr);

            CairoSurface(const CairoSurface&) = delete;
            CairoSurface& operator=(const CairoSurface&) = delete;

            cairo_surface_t* getSurface();
            void updateSurface(cairo_surface_t* surfaceI);
            cairo_t* getCr();
            void updateCr(cairo_t* crI);
            ~CairoSurface();
    };
}