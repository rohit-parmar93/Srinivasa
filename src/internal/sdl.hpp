#pragma once
#include <SDL3/SDL.h>
#include <string>

namespace srn{
    class SdlWindow{
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;
        SDL_Texture* texture = nullptr;

        static int count;

        void setup(std::string windowTitle,int width,int height);
        void close();

        public:
            SdlWindow();

            SdlWindow(const SdlWindow&) = delete;
            SdlWindow& operator =(const SdlWindow&) = delete;

            void show(std::string windowTitle,unsigned char* pixels,int stride,int width,int height);
            
            ~SdlWindow();
    };
}