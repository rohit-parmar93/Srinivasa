#include "renderer.hpp"
#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

srn::Renderer::Renderer(int w,int h,Color c):width(w),height(h),color(c.r,c.g,c.b,c.a),cairo(w,h,c){}

void srn::Renderer::updateColor(Color c){
    color = c;
    cairo.paintSurface(color);
}

void srn::Renderer::show(std::string windowtitle){
    cairo.stop();
    unsigned char* pixels = cairo.getPixels();
    int stride = cairo.getStride();
    sdl.show(windowtitle,pixels,stride,width,height);
}

void srn::Renderer::toPNG(std::string fileName){
    cairo.toPng(fileName);
}