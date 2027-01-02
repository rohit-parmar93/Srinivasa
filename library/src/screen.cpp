#include "srinivasa/screen.hpp"
#include "internal/renderer.hpp"
#include <stdexcept>
#include <filesystem>

struct srn::Screen::Impl{
    screenConfig cfg;
    PixelPoint Origin;
    Color color;
    Renderer renderer;
    Impl(screenConfig cfgI, PixelPoint OriginI, Color c) : cfg(cfgI), Origin(OriginI), color(c), renderer(cfg.getWidth(),cfg.getHeight(),c){}
};

srn::Screen::Screen(screenConfig cfgI, PixelPoint OriginI, Color colorI) : impl(std::make_unique<Impl>(cfgI, OriginI, colorI)){}

srn::Screen::Screen(screenConfig cfgI, Color colorI) : impl(std::make_unique<Impl>(cfgI, PixelPoint{cfgI.getWidth()/2.0, cfgI.getHeight()/2.0}, colorI)){}

srn::Screen::Screen(int w, int h, double scaleI, PixelPoint OriginI, Color colorI) : Screen(screenConfig{w, h, scaleI}, OriginI, colorI){}

srn::Screen::Screen(int w, int h, double scaleI, Color colorI) : Screen(screenConfig{w, h, scaleI}, colorI){}

srn::Screen::Screen(int w,int h, Color colorI): Screen(screenConfig{w,h}, colorI){}

srn::Screen::Screen() : Screen(screenConfig()){}

bool srn::Screen::surfaceReady() const {
    return impl->renderer.surfaceReady();
}

void srn::Screen::updateScale(double scaleI){
    impl->cfg.updateScale(scaleI);
}

void srn::Screen::updateOrigin(PixelPoint OriginI){
    impl->Origin.update(OriginI.getX(),OriginI.getY());
}

void srn::Screen::updateOrigin(double xI, double yI){
    impl->Origin.update(xI,yI);
}

void srn::Screen::updateColor(double rI, double gI, double bI, double aI){
    impl->color.update(rI, gI, bI, aI);
    impl->renderer.paintSurface(impl->color);
}

void srn::Screen::updateColor(Color colorI){
    impl->color.update(colorI);
    impl->renderer.paintSurface(impl->color);
}

srn::PixelPoint srn::Screen::toPixel(const Point &P) const {
    double xPixel = impl->Origin.getX() + P.getX() * impl->cfg.getScale();
    double yPixel = impl->Origin.getY() - P.getY() * impl->cfg.getScale();
    return PixelPoint(xPixel,yPixel);
}

srn::Point srn::Screen::toPoint(const PixelPoint &P) const {
    double xPoint = (P.getX() - impl->Origin.getX()) / impl->cfg.getScale();
    double yPoint = (impl->Origin.getY() - P.getY()) / impl->cfg.getScale();
    return Point(xPoint,yPoint);
}

bool srn::Screen::save(const std::string& fileName) const {
    return impl->renderer.toPNG(fileName);
}

bool srn::Screen::play(const srn::animator<srn::Color>& animation, const std::string& windowTitle){
    if(impl->renderer.openWindow(windowTitle, impl->cfg.getWidth(), impl->cfg.getHeight()) == false) return false;

    bool ok = true;
    while(ok && impl->renderer.isWindowOpen()){
        impl->color = animation.getState(impl->renderer.getElapsed());
        ok = impl->renderer.drawFrame(impl->color);
        impl->renderer.waitFrame();
    }

    impl->renderer.close();
    return ok;
}

bool srn::Screen::save(const std::string& fileName, const srn::animator<Color>& animation, int fps){
    if(fps <= 0){
        throw std::invalid_argument("invalid fps is given\n");
    }

    int totalFrame = (int)(animation.getDuration()*fps + 0.5);   //x.5 or greater converted to x+1 and less to x, because (int) truncation decimal part toward 0
  
    std::filesystem::remove_all(".frames");
    std::filesystem::create_directory(".frames");
    for(int currFrame = 0; currFrame<=totalFrame; currFrame++){
        double elapsed = (double)currFrame/fps;
        impl->color = animation.getState(elapsed);
        if(impl->renderer.paintSurface(impl->color) == false) return false;
        if(impl->renderer.toPNG(".frames/" + std::to_string(currFrame) + ".png") == false) return false;
    }

    if(impl->renderer.toVideo(".frames", fileName, fps) == false)    return false;

    std::filesystem::remove_all(".frames");
    return true;
}

srn::Screen::~Screen() = default;