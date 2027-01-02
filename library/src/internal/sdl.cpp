#include "sdl.hpp"

int srn::SdlWindow::count = 0;

srn::SdlWindow::SdlWindow(){
    count++;
}

bool srn::SdlWindow::setupSdl(std::string windowTitle, int width, int height ){
    if(!SDL_Init(SDL_INIT_VIDEO)){
        return false;
    }

    window = SDL_CreateWindow(windowTitle.c_str(), width, height, 0);
    if(window == nullptr){
        clearSdl();
        return false;
    }

    renderer = SDL_CreateRenderer(window,nullptr);
    if(renderer == nullptr){
        clearSdl();
        return false;
    }

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, width, height);
    if(texture == nullptr){
        clearSdl();
        return false;
    }

    startTime = SDL_GetTicks();

    return true;
}

bool srn::SdlWindow::isWindowOpen(){

    SDL_Event e;
    while(SDL_PollEvent(&e)){
        if(e.type == SDL_EVENT_QUIT) return false;
    }
    return window && renderer && texture;
}

bool srn::SdlWindow::show(const unsigned char* pixels, int stride){
    return SDL_UpdateTexture(texture, nullptr, pixels, stride) && SDL_RenderTexture(renderer, texture, nullptr, nullptr) && SDL_RenderPresent(renderer);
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

double srn::SdlWindow::getElapsed() const{
    return (SDL_GetTicks() - startTime) / 1000.0;
}

void srn::SdlWindow::waitFrame() const{
    SDL_Delay(16);
}

srn::SdlWindow::~SdlWindow(){
    clearSdl();
    
    count--;
    if(count == 0){
        SDL_Quit();
    }
}