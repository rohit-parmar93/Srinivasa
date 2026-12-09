#include "sdl.hpp"
#include "cairo.hpp"
#include "srinivasa/color.hpp"
#include <string>

namespace srn{
    class Renderer{
        int width;
        int height;
        Color color;
        srn::CairoSurface cairo;
        srn::SdlWindow sdl;

        public:
            Renderer(int w,int h,Color c);
            void updateColor(Color c);
            void paintSurface();
            void sdlSetup(std::string windowTitle);
            void draw(std::string windowTitle);
            void toPNG(std::string fileName);
    };
}