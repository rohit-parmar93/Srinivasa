#include "cairo.hpp"
#include <cairo/cairo.h>
#include <string>
#include <stdexcept>

srn::CairoSurface::CairoSurface(int width,int height,Color color){
    surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32,width,height);
    if(cairo_surface_status(surface) != CAIRO_STATUS_SUCCESS){
        clearCairo();
    }
    else{
        cr = cairo_create(surface);
        if(cairo_status(cr) != CAIRO_STATUS_SUCCESS){
            clearCairo();
        }
        else{
            cairoWorks = true;
            if(paintSurface(color) == false){
                clearCairo();
            }
            else cairoWorks = true; 
        }
    }
}

bool srn::CairoSurface::surfaceReady(){
    return cairoWorks;
}

void srn::CairoSurface::clearCairo(){
    cairoWorks = false;

    if(cr != nullptr){
        cairo_destroy(cr);
        cr = nullptr;
    }

    if(surface != nullptr){
        cairo_surface_destroy(surface);
        surface = nullptr;
    }
}

bool srn::CairoSurface::paintSurface(Color color){
    if(cairoWorks == false) return false;

    cairo_set_source_rgba(cr,color.r,color.g,color.b,color.a);
    cairo_paint(cr);

    if(cairo_status(cr) != CAIRO_STATUS_SUCCESS){
        return false;
    }

    return true;
}

bool srn::CairoSurface::toPng(std::string fileName){
    if(cairoWorks == false){
        return false;
    }

    if(cairo_surface_write_to_png(surface,fileName.c_str()) != CAIRO_STATUS_SUCCESS){
        return false;
    }

    return true;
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
    clearCairo();
}