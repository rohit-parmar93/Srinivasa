# Srinivasa

**A C++ library for mathematical and physical visualization.**

Named after the Indian mathematician **Srinivasa Ramanujan**, Srinivasa aims to be a C++ framework for drawing and animating mathematical concepts and, later, physical systems, in the spirit of tools like Manim.

Built with **C++20, SDL3 and Cairo**.

**Current version: v0.0.3 (early prototype)**

> Srinivasa is experimental and under active development. APIs and internal structure may change significantly between releases. It is a practice and open-source project.

## Current features

- Create a screen with a custom size, scale, origin and background color.
- Display the screen in a window.
- Export the screen as a PNG image.
- Change the background color of an existing screen.
- Convert between math coordinates (`Point`) and pixel coordinates (`PixelPoint`).
- Input validation: invalid values (NaN, infinity, zero or negative sizes, non-positive scale) throw `std::invalid_argument`. Color values slightly outside 0 to 1 are clamped instead, and a warning is printed if they are far outside.
- Operations such as `show()` and `save()` return `bool`, so you can check whether they succeeded.

Drawing shapes is not implemented yet. See the roadmap below.

## Requirements

- A C++20 compiler (GCC or Clang)
- CMake 3.20 or newer
- pkg-config
- SDL3 (development files)
- Cairo (development files)

Install the SDL3 and Cairo development packages with your system's package manager. Package names differ between distributions, and SDL3 is recent, so it may not be available in older repositories. In that case, build SDL3 from source (see the [SDL website](https://www.libsdl.org/)).

Srinivasa is developed on Linux. Other platforms have not been tested.

## Building

```bash
git clone https://github.com/rohit-parmar93/Srinivasa.git
cd Srinivasa
cmake -S . -B build
cmake --build build
```

Run the example **from the repository root**, because it saves images using relative paths such as `examples/image1.png`:

```bash
./build/app
```

## Example

```cpp
#include "srinivasa/srinivasa.hpp"

int main(){

    srn::Screen screen(srn::screenConfig{500,500,25},srn::PixelPoint{250,250}, srn::Color{0.1,0.55,0.55,1.0});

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
```

This creates a 500x500 screen with scale 25 and the origin at its center, saves it as a PNG, shows it in a window, then repeats with two other background colors. Close each window to continue to the next.

The same code is in [`examples/main.cpp`](examples/main.cpp).

The first window looks like this:

![Example output](examples/image1.png)

## Error handling

Invalid input (a NaN or infinite value, a width or height below 1, a scale of 0 or less) throws `std::invalid_argument`, so wrap construction in a `try` block if the values come from a user:

```cpp
try {
    srn::screenConfig cfg{0, 500, 25};   // width 0 is invalid
} catch (const std::invalid_argument& e) {
    // e.what() tells you which value was wrong
}
```

Operations that can fail at run time, such as `show()` and `save()`, do not throw. They return `false`.

## Using Srinivasa in your own project

Srinivasa builds as a CMake library target named `srinivasa`. Include everything through one header:

```cpp
#include "srinivasa/srinivasa.hpp"
```

All public types live in the `srn` namespace.

## Coordinates

Srinivasa uses two kinds of positions:

| Type | Meaning |
|---|---|
| `srn::PixelPoint` | A position in pixels, with the origin at the top-left of the image and y growing downward. |
| `srn::Point` | A position in math coordinates, relative to the screen's origin and scaled by the screen's scale, with y growing upward. |

A `Screen` converts between them with `toPixel()` and `toPoint()`.

## Project layout

```text
include/srinivasa/   Public headers (what users include)
src/                 Library implementation
src/internal/        Private wrappers around SDL and Cairo (not part of the public API)
examples/            Example program and output images
```

The public API does not expose SDL or Cairo types. Those are hidden inside the library.

## Known limitations

- No shapes yet: only the background can be drawn.
- Changing the background color repaints the whole surface.
- Real-time rendering, video export and animation are not implemented.
- When an operation fails, you only get `false`, not the reason.
- Only tested on Linux.

## Roadmap

- Error log for failed operations
- Lines, circles and an xy (Cartesian) plane
- More shapes and mathematical objects
- Function plotting
- Real-time rendering and animation
- Video export
- Physics objects and simulations

These are plans, not promises, and none of them exist yet.

## Contributing

Bug reports, ideas and pull requests are welcome.

1. Fork the repository.
2. Create a branch for your change.
3. Make your change and test it.
4. Open a pull request describing what you changed and why.

For large changes, please open an issue first to discuss them.

## License

Srinivasa is released under the **MIT License**. See [LICENSE](LICENSE).

It depends on SDL3 (zlib license) and Cairo (LGPL 2.1 or MPL 1.1), which keep their own licenses. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
