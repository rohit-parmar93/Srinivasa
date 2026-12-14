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
            isReady = true;
            if(paintSurface(color) == false){
                clearCairo();
            }
        }
    }
}

bool srn::CairoSurface::surfaceReady() const {
    return isReady;
}

void srn::CairoSurface::clearCairo(){
    isReady = false;

    if(cr != nullptr){
        cairo_destroy(cr);
        cr = nullptr;
    }

    if(surface != nullptr){
        cairo_surface_destroy(surface);
        surface = nullptr;
    }
}

bool srn::CairoSurface::paintSurface(Color color) const {
    if(isReady == false) return false;

    cairo_set_source_rgba(cr,color.getR(),color.getG(),color.getB(),color.getA());
    cairo_paint(cr);

    if(cairo_status(cr) != CAIRO_STATUS_SUCCESS){
        return false;
    }

    return true;
}

bool srn::CairoSurface::toPng(std::string fileName) const {
    if(isReady == false){
        return false;
    }

    if(cairo_surface_write_to_png(surface,fileName.c_str()) != CAIRO_STATUS_SUCCESS){
        return false;
    }

    return true;
}

unsigned char* srn::CairoSurface::getPixels() const {
    if(isReady == false) return nullptr;

    return cairo_image_surface_get_data(surface);
}

int srn::CairoSurface::getStride() const {
    if(isReady == false) return 0;
    
    return cairo_image_surface_get_stride(surface);
}

bool srn::CairoSurface::stop() const {
    if(isReady == false) return false;
    

    cairo_surface_flush(surface);
    return true;
}

int srn::CairoSurface::getWidth() const{
    if(isReady == false)    return 0;

    return cairo_image_surface_get_width(surface);
}

int srn::CairoSurface::getHeight() const{
    if(isReady == false)    return 0;

    return cairo_image_surface_get_height(surface);
}

srn::CairoSurface::~CairoSurface(){
    clearCairo();
}