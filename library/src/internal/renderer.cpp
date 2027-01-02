#include "renderer.hpp"
#include "ffmpeg.hpp"

srn::Renderer::Renderer(int width, int height, srn::Color c):cairo(width, height, c){}

bool srn::Renderer::surfaceReady(){
    return cairo.surfaceReady();
}

bool srn::Renderer::paintSurface(Color c){
    if(surfaceReady() == false){
        return false;
    }

    if(cairo.paintSurface(c) == false){
        return false;
    }

    return true;
}

bool srn::Renderer::openWindow(std::string title, int width, int height){
    return sdl.setupSdl(title, width, height);
}

bool srn::Renderer::isWindowOpen(){
    return sdl.isWindowOpen();
}

double srn::Renderer::getElapsed() const{
    return sdl.getElapsed();
}

bool srn::Renderer::drawFrame(Color color){

    if(paintSurface(color) == false) return false;

    if(surfaceReady() == false)     return false;
    
    if(!cairo.stop())   return false;

    unsigned char* pixels = cairo.getPixels();

    if(pixels == nullptr)   return false;

    int stride = cairo.getStride();

    if(stride == 0) return false;

    return sdl.show(pixels, stride);
}

void srn::Renderer::waitFrame() const{
    sdl.waitFrame();
}

void srn::Renderer::close(){
    sdl.clearSdl();
}

bool srn::Renderer::toPNG(const std::string& fileName) const {
    return cairo.toPng(fileName);
}

bool srn::Renderer::toVideo(const std::string& frameDir, const std::string& outputFile, int frame) const {
    return makeVideo(frameDir, outputFile, frame);
}