#include "sdl.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <stdexcept>
#include <string>

int srn::SdlWindow::count = 0;

srn::SdlWindow::SdlWindow(){
    count++;
}

bool srn::SdlWindow::setupSdl(std::string windowTitle,int width,int height ){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        return false;
    }

    window = SDL_CreateWindow(windowTitle.c_str(),width,height,0);
    if(window == nullptr){
        clearSdl();
        return false;
    }

    renderer = SDL_CreateRenderer(window,nullptr);
    if(renderer == nullptr){
        clearSdl();
        return false;
    }

    texture = SDL_CreateTexture(renderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,width,height);
    if(texture == nullptr){
        clearSdl();
        return false;
    }

    return true;
}

bool srn::SdlWindow::show(std::string windowTitle,unsigned char* pixels,int stride,int width,int height){
    if(setupSdl(windowTitle,width,height) == false) return false;

    bool running = true;
    while(running){
        SDL_Event e;
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_EVENT_QUIT) running = false;
        }

        if(SDL_UpdateTexture(texture, nullptr, pixels, stride) == false){
            clearSdl();
            return false;
        }
        
        if(SDL_RenderTexture(renderer, texture, nullptr, nullptr) == false){
            clearSdl();
            return false;
        }

        if(SDL_RenderPresent(renderer) == false){
            clearSdl();
            return false;
        }
    }

    clearSdl();

    return true;
}

void srn::SdlWindow::clearSdl(){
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
    clearSdl();
    
    count--;
    if(count == 0){
        SDL_Quit();
    }
}