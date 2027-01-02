#pragma once
#include <SDL3/SDL.h>
#include <string>

namespace srn{
    class SdlWindow{
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;
        SDL_Texture* texture = nullptr;
        Uint64 startTime = 0;
        static int count;

        public:
            SdlWindow();

            SdlWindow(const SdlWindow&) = delete;
            SdlWindow& operator = (const SdlWindow&) = delete;

            bool setupSdl(std::string windowTitle, int width, int height);
            bool isWindowOpen();
            double getElapsed() const;
            bool show(const unsigned char* pixels, int stride);
            void waitFrame() const;
            void clearSdl();
            
            ~SdlWindow();
    };
}