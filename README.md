# Srinivasa

A C++20 library for maths and physics visualisation, built on SDL3 and Cairo.

It is at an early stage. Today it can:

- open a window and fill it with a colour
- animate the background from one colour to another
- save the screen as a PNG
- save an animation as an MP4 video

## Requirements

- Linux with Bash
- `g++` with C++20 support
- `pkg-config`
- SDL3 and Cairo, with their development headers
- `ffmpeg` with the `libopenh264` encoder (for video)

On Fedora:

```bash
sudo dnf install gcc-c++ pkgconf-pkg-config SDL3-devel cairo-devel ffmpeg-free openh264
```

## Setup

The scripts expect the project to be at `~/Srinivasa`. From that folder:

```bash
chmod +x scripts/srinivasa.sh
mkdir -p ~/.local/bin
ln -sf "$PWD/scripts/srinivasa.sh" ~/.local/bin/srinivasa
srinivasa update
```

If `srinivasa` is not found, add `~/.local/bin` to your `PATH`.

## Commands

| Command | What it does |
|---|---|
| `srinivasa update` | Rebuilds the library |
| `srinivasa build file.cpp` | Builds your program into `bin/` next to the file |
| `srinivasa run file.cpp` | Builds it, then runs it from `media/` next to the file |

Run `srinivasa update` after changing any library code.

## Example

`example/main.cpp`:

```cpp
#include <iostream>
#include "srinivasa/srinivasa.hpp"

int main(){
    srn::Screen screen(500, 500, srn::Color(0, 0, 0));
    srn::animator<srn::Color> anim(srn::Color(1, 0, 0), srn::Color(0, 0, 1), 4.0);

    screen.play(anim, "Srinivasa");          // show in a window
    screen.save("last.png");                 // save the current picture

    if(!screen.save("color.mp4", anim, 60))  // save as video at 60 fps
        std::cout << "Video creation failed\n";
}
```

```bash
srinivasa run example/main.cpp
```

Close the window to continue. The files appear in `example/media/`.

## Basics

- Colour channels (red, green, blue, opacity) range from 0 to 1.
- Durations are in seconds.
- Saving a video creates a temporary `.frames/` folder in the current directory.
  An existing folder with that name is deleted.

## Layout

```
library/
  include/srinivasa/   public headers
  src/                 library source
  src/internal/        SDL3, Cairo and ffmpeg code
scripts/
  build.sh             builds .obj/libsrinivasa.a
  srinivasa.sh         the srinivasa command
example/               sample program
docs/                  third-party notices
```

Source files in `src/` and `src/internal/` need different names.

## License

MIT, see [LICENSE](LICENSE). Dependencies are listed in
[docs/THIRD_PARTY_NOTICES.md](docs/THIRD_PARTY_NOTICES.md).
