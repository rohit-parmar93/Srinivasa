# Srinivasa

**A C++ library for mathematical and physical visualization.**

Named after the Indian mathematician **Srinivasa Ramanujan**, Srinivasa aims to provide a C++ framework for representing, drawing, and visualizing mathematical concepts and physical systems.

Built using **C++20, SDL3, and Cairo**.

**Current Version: v0.0.1 (Early Prototype)**

Srinivasa is currently in its early development stage. It can create screens with customizable dimensions and background colors, display them in windows, and export them as PNG images.

The long-term goal is to develop Srinivasa into a library capable of visualizing mathematical objects, plotting functions, creating animations, and eventually simulating physical systems.

Srinivasa is an experimental project under active development. Its APIs and internal architecture may change significantly between releases.

## Current Features

- Create screens with customizable dimensions.
- Set background colors using RGBA values.
- Display screens in windows.
- Update screen background colors.
- Export screens as PNG images.

## Requirements

To build Srinivasa, you need:

- A C++20-compatible compiler.
- CMake 3.20 or newer.
- SDL3.
- Cairo.
- pkg-config.

## Building from Source

Make sure the required dependencies are installed on your system.

Clone the repository:

```bash
git clone https://github.com/rohit-parmar93/Srinivasa.git
```

Navigate into the project directory:

```bash
cd Srinivasa
```

Configure the project:

```bash
cmake -S . -B build
```

Build the project:

```bash
cmake --build build
```

Run the example application:

```bash
./build/app
```

## Example

```cpp
#include "srinivasa/screen.hpp"

int main() {

    srn::Screen screen(
        800,
        800,
        srn::PixelPoint{400, 400},
        10.0,
        srn::Color{0.1, 0.55, 0.55, 1.0}
    );

    screen.save("examples/image1.png");
    screen.show("ex-1");

    screen.updateColor(srn::Color{0.55, 0.55, 0.1, 1.0});
    screen.save("examples/image2.png");
    screen.show("ex-2");

    screen.updateColor(srn::Color{0.55, 0.1, 0.55, 1.0});
    screen.save("examples/image3.png");
    screen.show("ex-3");

    return 0;
}
```

This example demonstrates screen creation, background color customization, displaying screens, updating colors, and exporting images as PNG files.

## Project Structure

```text
Srinivasa/
│
├── CMakeLists.txt
├── README.md
├── LICENSE
├── THIRD_PARTY_NOTICES.md
├── .gitignore
│
├── include/
│   └── srinivasa/
│       ├── srinivasa.hpp
│       ├── color.hpp
│       ├── coordinates.hpp
│       └── screen.hpp
│
├── src/
│   ├── color.cpp
│   ├── coordinates.cpp
│   ├── screen.cpp
│   └── internal/
│       ├── cairo.cpp
│       ├── sdl.cpp
│       └── renderer.cpp
│
└── examples/
    └── main.cpp
```

## Third-Party Dependencies

Srinivasa uses the following third-party libraries:

| Library | Purpose | License |
|---|---|---|
| SDL3 | Window management and event handling | zlib |
| Cairo | 2D graphics rendering | LGPL 2.1 or MPL 1.1 |

These libraries are developed and maintained by their respective authors and organizations. They retain their original licenses.

For additional licensing information, see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Planned Features

- Geometric primitives such as points, lines, and circles.
- Cartesian coordinate systems and axes.
- Mathematical function plotting.
- Curves and mathematical visualizations.
- Animation and time-dependent visualizations.
- Physical objects and simulations.

These are planned features and are not yet implemented.

## Contributing

Contributions, bug reports, and feature suggestions are welcome.

If you want to contribute:

1. Fork the repository.
2. Create a new branch for your changes.
3. Make your changes and test them.
4. Submit a pull request describing your changes.

For major changes, please open an issue first to discuss the proposed modification.

## License

Srinivasa is licensed under the **MIT License**.

You are free to use, modify, and distribute Srinivasa under the terms of the MIT License.

See the [LICENSE](LICENSE) file for the complete license text.

Third-party dependencies retain their respective licenses. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for details.