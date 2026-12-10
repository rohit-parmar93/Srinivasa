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
            bool surfaceReady();
            void updateColor(Color c);
            bool show(std::string windowtitle);
            bool toPNG(std::string fileName);
    };
}