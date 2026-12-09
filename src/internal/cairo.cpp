#include "cairo.hpp"
#include <cairo/cairo.h>
#include <string>
#include <stdexcept>

srn::CairoSurface::CairoSurface(int width,int height,Color color){
    surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,width,height);
    cr = cairo_create(surface);
    paintSurface(color);
}

void srn::CairoSurface::toPng(std::string fileName){
    cairo_surface_write_to_png(surface,fileName.c_str());
}

void srn::CairoSurface::paintSurface(Color color){
    cairo_set_source_rgba(cr,color.r,color.g,color.b,color.a);
    cairo_paint(cr);
}

unsigned char* srn::CairoSurface::getPixels(){
    return cairo_image_surface_get_data(surface);
}

int srn::CairoSurface::getStride(){
    return cairo_image_surface_get_stride(surface);
}

void srn::CairoSurface::stop(){
    cairo_surface_flush(surface);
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