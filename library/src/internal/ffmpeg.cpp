#include "ffmpeg.hpp"
#include <cstdlib>

bool srn::makeVideo(const std::string& frameFolder, const std::string& outputName, int fps){
    std::string vidGenCmd = "ffmpeg -loglevel error -y -framerate " + std::to_string(fps) + " -i \"" + frameFolder + "/%d.png\"" + " -vf \"crop=trunc(iw/2)*2:trunc(ih/2)*2\"" + " -c:v libopenh264 -pix_fmt yuv420p \"" + outputName + "\"";

    return (std::system(vidGenCmd.c_str()) == 0);
}