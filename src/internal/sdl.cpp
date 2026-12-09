#include "sdl.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <stdexcept>
#include <string>

int srn::SdlWindow::count = 0;

srn::SdlWindow::SdlWindow(){
    count++;
}

void srn::SdlWindow::setup(std::string windowTitle,int width,int height){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        throw std::runtime_error("SDL init video fails : " + (std::string)SDL_GetError());
    }

    window = SDL_CreateWindow(windowTitle.c_str(),width,height,0);
    if(window == nullptr){
        throw std::runtime_error("window creation failed : " + (std::string)SDL_GetError());
    }

    renderer = SDL_CreateRenderer(window,nullptr);
    if(renderer == nullptr){
        throw std::runtime_error("renderer creation failed : " + (std::string)SDL_GetError());
    }

    texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,width,height);
    if(texture == nullptr){
        throw std::runtime_error("texture creation failed : " + (std::string)SDL_GetError());
    }
}

void srn::SdlWindow::show(std::string windowTitle,unsigned char* pixels,int stride,int height,int width){
    setup(windowTitle,width,height);

    bool running = true;
    while(running){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT) running = false;
        }

        SDL_UpdateTexture(texture, nullptr, pixels, stride);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    close();
}

void srn::SdlWindow::close(){
    if(texture != nullptr){
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    if(renderer != nullptr){
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if(window != nullptr){
        SDL_DestroyWindow(window);
        window = nullptr;
    }
}

srn::SdlWindow::~SdlWindow(){
    if(texture != nullptr){
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    if(renderer != nullptr){
        SDL_DestroyRenderer(renderer);
        renderer = nullptr;
    }

    if(window != nullptr){
        SDL_DestroyWindow(window);
        window = nullptr;
    }
    
    count--;
    if(count == 0){
        SDL_Quit();
    }
}