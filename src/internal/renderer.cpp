#include "renderer.hpp"
#include <stdexcept>
#include <string>

srn::Renderer::Renderer(int width,int height,Color c):cairo(width,height,c){}

bool srn::Renderer::surfaceReady(){
    return cairo.surfaceReady();
}

bool srn::Renderer::updateColor(Color c){
    if(surfaceReady() == false){
        return false;
    }

    if(cairo.paintSurface(c) == false){
        return false;
    }

    return true;
}

bool srn::Renderer::show(std::string windowtitle){
    if(surfaceReady() == false)     return false;
    
    if(!cairo.stop())   return false;

    unsigned char* pixels = cairo.getPixels();

    if(pixels == nullptr)   return false;

    int stride = cairo.getStride();

    if(stride == 0) return false;

    int width = cairo.getWidth();
    int height = cairo.getHeight();

    if(width == 0 || height == 0) return false;
    
    return sdl.show(windowtitle,pixels,stride,width,height);
}

bool srn::Renderer::toPNG(std::string fileName){
    return cairo.toPng(fileName);
}