#include <iostream>
#include "srinivasa/srinivasa.hpp"

int main(){

    srn::Screen screen(500,500,1.0,srn::PixelPoint(250, 250),srn::Color(0.5,0.2,0.2,1));
    srn::animator<srn::Color> anim(srn::Color(1,0,0), srn::Color(0, 1, 0.4), 10);

    if(screen.save("color.mp4", anim, 60) == false) std::cout<<"Video createion failed\n";

    return 0;
}