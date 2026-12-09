#include "renderer.hpp"
#include <cairo/cairo.h>
#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

srn::Renderer::Renderer(int w,int h,Color c):width(w),height(h),color(c.r,c.g,c.b,c.a){
    cairo.updateSurface(cairo_image_surface_create(CAIRO_FORMAT_ARGB32,width,height));
    cairo.updateCr(cairo_create(cairo.getSurface()));
    paintSurface();
}

void srn::Renderer::updateColor(Color c){
    color = c;
}

void srn::Renderer::paintSurface(){
    cairo_set_source_rgba(cairo.getCr(),color.r,color.g,color.b,color.a);
    cairo_paint(cairo.getCr());
}

void srn::Renderer::sdlSetup(std::string WindowTitle){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        throw std::runtime_error("SDL init video fails : " + (std::string)SDL_GetError());
    }
    sdl.updateWindow(SDL_CreateWindow(WindowTitle.c_str(),width,height,0));
    sdl.updateRenderer(SDL_CreateRenderer(sdl.getWindow(),nullptr));
    sdl.updateTexture(SDL_CreateTexture(sdl.getRenderer(),SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,width,height));
}

void srn::Renderer::draw(std::string windowtitle){
    sdlSetup(windowtitle);
    bool running = true;
    paintSurface();
    while(running){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT) running = false;
        }

        cairo_surface_flush(cairo.getSurface());
        unsigned char* pixels = cairo_image_surface_get_data(cairo.getSurface());
        int stride = cairo_image_surface_get_stride(cairo.getSurface());
        SDL_UpdateTexture(sdl.getTexture(), nullptr, pixels, stride);

        SDL_RenderTexture(sdl.getRenderer(), sdl.getTexture(), nullptr, nullptr);
        SDL_RenderPresent(sdl.getRenderer());
    }
}

void srn::Renderer::toPNG(std::string fileName){
    paintSurface();
    cairo_surface_write_to_png(cairo.getSurface(),fileName.c_str());
}