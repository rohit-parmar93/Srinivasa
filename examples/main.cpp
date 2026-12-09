#include "srinivasa/srinivasa.hpp"

int main(){

    srn::Screen screen(800,800,srn::PixelPoint{400,400},10.0,srn::Color{0.1,0.55,0.55,1.0});

    screen.save("examples/image1.png");
    screen.show("ex-1");

    screen.updateColor(srn::Color{0.55,0.55,0.1,1});
    screen.save("examples/image2.png");
    screen.show("ex-2");

    screen.updateColor(srn::Color{0.55,0.1,0.55,1});
    screen.save("examples/image3.png");
    screen.show("ex-3");

    return 0;
}