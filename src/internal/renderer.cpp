#include "renderer.hpp"
#include <stdexcept>
#include <string>

srn::Renderer::Renderer(int w,int h,Color c):width(w),height(h),color(c.r,c.g,c.b,c.a),cairo(w,h,c){}

bool srn::Renderer::surfaceReady(){
    return cairo.surfaceReady();
}

void srn::Renderer::updateColor(Color c){
    color = c;
    cairo.paintSurface(color);
}

bool srn::Renderer::show(std::string windowtitle){
    cairo.stop();
    unsigned char* pixels = cairo.getPixels();
    int stride = cairo.getStride();
    return sdl.show(windowtitle,pixels,stride,width,height);
}

bool srn::Renderer::toPNG(std::string fileName){
    return cairo.toPng(fileName);
}