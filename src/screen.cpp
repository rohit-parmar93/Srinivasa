#include "srinivasa/screen.hpp"
#include "internal/renderer.hpp"
#include <stdexcept>
#include <cmath>
#include <string>

struct srn::Screen::Impl{
    screenConfig scnCfg;
    PixelPoint Origin;
    Color color;
    Renderer renderer;
    Impl(screenConfig scnCfgI, PixelPoint OriginI, Color c) :scnCfg(scnCfgI), Origin(OriginI.getX(),OriginI.getY()), color(c.getR(),c.getG(),c.getB(),c.getA()), renderer(scnCfg.getWidth(),scnCfg.getHeight(),c){}
};

srn::Screen::Screen(int w, int h, double scaleI, PixelPoint OriginI, Color colorI) : Screen(screenConfig{w, h, scaleI}, OriginI, colorI){}

srn::Screen::Screen(int w,int h): Screen(screenConfig{w,h}, PixelPoint{w/2.0,h/2.0}, Color{}){}
srn::Screen::Screen():Screen(screenConfig{}){}

srn::Screen::Screen(screenConfig scnCfgI) : Screen(scnCfgI,{scnCfgI.getWidth()/2.0,scnCfgI.getHeight()/2.0},Color{}){}
srn::Screen::Screen(screenConfig scnCfgI, PixelPoint OriginI, Color colorI) : impl(std::make_unique<Impl>(scnCfgI, OriginI, colorI)){}

bool srn::Screen::surfaceReady() const {
    return impl->renderer.surfaceReady();
}

void srn::Screen::updateScale(double scaleI){
    impl->scnCfg.updateScale(scaleI);
}

void srn::Screen::updateOrigin(PixelPoint OriginI){
    impl->Origin.update(OriginI.getX(),OriginI.getY());
}

void srn::Screen::updateOrigin(double xI,double yI){
    impl->Origin.update(xI,yI);
}

void srn::Screen::updateColor(Color colorI){
    impl->color.update(colorI);
    impl->renderer.updateColor(impl->color);
}

srn::PixelPoint srn::Screen::toPixel(const Point &P) const {
    double xPixel = impl->Origin.getX() + P.getX() * impl->scnCfg.getScale();
    double yPixel = impl->Origin.getY() - P.getY() * impl->scnCfg.getScale();
    return PixelPoint(xPixel,yPixel);
}

srn::Point srn::Screen::toPoint(const PixelPoint &P) const {
    double xPoint = (P.getX() - impl->Origin.getX()) / impl->scnCfg.getScale();
    double yPoint = (impl->Origin.getY() - P.getY()) / impl->scnCfg.getScale();
    return Point(xPoint,yPoint);
}

bool srn::Screen::save(const std::string fileName) const {
    return impl->renderer.toPNG(fileName);
}

bool srn::Screen::show(const std::string windowTitle) const {
    return impl->renderer.show(windowTitle);
}

srn::Screen::~Screen(){}