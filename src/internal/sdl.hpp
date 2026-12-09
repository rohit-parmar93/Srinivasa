#pragma once
#include <SDL3/SDL.h>

namespace srn{
    class SdlWindow{
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;
        SDL_Texture* texture = nullptr;
        static int count;

        public:
            SdlWindow();
            SdlWindow(SDL_Window* windowI,SDL_Renderer *rendererI,SDL_Texture* textureI);

            SdlWindow(const SdlWindow&) = delete;
            SdlWindow& operator =(const SdlWindow&) = delete;

            SDL_Window* getWindow();
            SDL_Renderer* getRenderer();
            SDL_Texture* getTexture();
            
            void updateWindow(SDL_Window* windowI);
            void updateRenderer(SDL_Renderer* rendererI);
            void updateTexture(SDL_Texture* textureI);
            ~SdlWindow();
    };
}