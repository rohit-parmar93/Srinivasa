#include "srinivasa/screen.hpp"
#include "internal/renderer.hpp"
#include <stdexcept>
#include <cmath>
#include <string>

int checkSize(int val,std::string name){
    if(val<=0){
        throw std::invalid_argument(name + "must be greater than 0");
    }
    return val;
}

double checkSize(double val,std::string name){
    if(val<=0){
        throw std::invalid_argument(name + "must be greater than 0");
    }
    return val;
}

struct srn::Screen::Impl{
    int width;
    int height;
    PixelPoint Origin;
    double scale;
    Color color;
    Renderer renderer;
    Impl(int w, int h,PixelPoint OriginI,double scaleI, Color c) : width(checkSize(w,"width")), height(checkSize(h,"height")), Origin(OriginI.x,OriginI.y), scale(checkSize(scaleI,"scale")), color(c.r,c.g,c.b,c.a), renderer(w, h, c){}
};

srn::Screen::Screen(int w,int h,PixelPoint OriginI,double scaleI,Color colorI) : impl(std::make_unique<Impl>(w, h, OriginI,scaleI, colorI)){}

srn::Screen::Screen(int w,int h) : impl(std::make_unique<Impl>(w, h, PixelPoint{w/2.0,h/2.0}, 10.0, srn::Color{1.0,1.0,1.0,1.0})){}
srn::Screen::Screen() : impl(std::make_unique<Impl>(500, 500, PixelPoint{250.0,250.0}, 10.0, srn::Color(1.0,1.0,1.0,1.0))){}

bool srn::Screen::surfaceReady(){
    return impl->renderer.surfaceReady();
}

void srn::Screen::updateScale(double scaleI){
    if(scaleI<=0 || !std::isfinite(scaleI))   throw std::invalid_argument("invalid scael, given");
    else    impl->scale = scaleI;
}

void srn::Screen::updateOrigin(PixelPoint OriginI){
    impl->Origin = OriginI;
}

void srn::Screen::updateColor(Color colorI){
    impl->color = colorI;
    impl->renderer.updateColor(impl->color);
}

srn::PixelPoint srn::Screen::toPixel(Point P){
    double xPixel = impl->Origin.x + P.x * impl->scale;
    double yPixel = impl->Origin.y - P.y * impl->scale;
    return PixelPoint(xPixel,yPixel);
}

srn::Point srn::Screen::toPoint(PixelPoint P){
    double xPoint = (P.x - impl->Origin.x) / impl->scale;
    double yPoint = (impl->Origin.y - P.y) / impl->scale;
    return Point(xPoint,yPoint);
}

bool srn::Screen::save(std::string fileName){
    return impl->renderer.toPNG(fileName);
}

bool srn::Screen::show(std::string windowTitle){
    return impl->renderer.show(windowTitle);
}

srn::Screen::~Screen(){}