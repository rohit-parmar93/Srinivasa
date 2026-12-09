#include "cairo.hpp"
#include <cairo/cairo.h>
#include <stdexcept>

srn::CairoSurface::CairoSurface(cairo_surface_t* surfaceI,cairo_t* crI){
    if(surfaceI == nullptr) throw std::invalid_argument("nullptr passed\n");
    surface = surfaceI;

    if(crI == nullptr)   throw std::invalid_argument("nullptr passed\n");
    cr = crI;
}

cairo_surface_t* srn::CairoSurface::getSurface(){
    return surface;
}

cairo_t* srn::CairoSurface::getCr(){
    return cr;
}

void srn::CairoSurface::updateSurface(cairo_surface_t* surfaceI){
    if(surfaceI == surface) return;
    if(surface != nullptr) cairo_surface_destroy(surface);
    surface = surfaceI;
}

void srn::CairoSurface::updateCr(cairo_t* crI){
    if(cr == crI) return;
    if(cr != nullptr) cairo_destroy(cr);
    cr = crI;
}

srn::CairoSurface::~CairoSurface(){
    if(cr != nullptr){
        cairo_destroy(cr);
        cr = nullptr;
    }

    if(surface != nullptr){
        cairo_surface_destroy(surface);
        surface = nullptr;
    }
}