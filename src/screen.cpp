#include "srinivasa/screen.hpp"
#include "internal/renderer.hpp"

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
    impl->renderer.updateColor(impl->color);
}

void srn::Screen::updateColor(Color colorI){
    impl->color.update(colorI);
    impl->renderer.updateColor(impl->color);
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

bool srn::Screen::show(const std::string& windowTitle) const {
    return impl->renderer.show(windowTitle);
}

srn::Screen::~Screen() = default;