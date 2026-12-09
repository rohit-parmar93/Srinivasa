#include "sdl.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <stdexcept>
#include <string>

int srn::SdlWindow::count = 0;

srn::SdlWindow::SdlWindow(){
    count++;
}

srn::SdlWindow::SdlWindow(SDL_Window* windowI,SDL_Renderer *rendererI,SDL_Texture* textureI){
    if(windowI == nullptr || rendererI == nullptr || textureI == nullptr){
        throw std::invalid_argument("nullptr passed\n" + (std::string)SDL_GetError());
    }

    window = windowI;
    renderer = rendererI;
    texture = textureI;

    count++;
}

SDL_Window* srn::SdlWindow::getWindow(){
    return window;
}

SDL_Renderer* srn::SdlWindow::getRenderer(){
    return renderer;
}

SDL_Texture* srn::SdlWindow::getTexture(){
    return texture;
}

void srn::SdlWindow::updateWindow(SDL_Window* windowI){
    if(windowI == nullptr){
        throw std::invalid_argument("nullptr passed\n" + (std::string)SDL_GetError());
    }
    if(window == windowI)   return;
    if(window != nullptr) SDL_DestroyWindow(window);
    window = windowI;
}

void srn::SdlWindow::updateRenderer(SDL_Renderer* rendererI){
    if(rendererI == nullptr){
        throw std::invalid_argument("nullptr passed\n" + (std::string)SDL_GetError());
    }
    if(renderer == rendererI) return;
    if(renderer != nullptr) SDL_DestroyRenderer(renderer);
    renderer = rendererI;
}

void srn::SdlWindow::updateTexture(SDL_Texture* textureI){
    if(textureI == nullptr){
        throw std::invalid_argument("nullptr passed\n" + (std::string)SDL_GetError());
    }
    if(texture == textureI) return;
    if(texture != nullptr) SDL_DestroyTexture(texture);
    texture = textureI;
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