# Srinivasa

A C++20 maths and simulation library built on SDL3 and Cairo.

## Requirements

- Linux with Bash
- `g++` with C++20 support
- `pkg-config`
- SDL3 and Cairo, with their development headers

## Setup

The scripts expect this folder to be at `~/Srinivasa`.

```bash
chmod +x ~/Srinivasa/build.sh
~/Srinivasa/build.sh
echo 'export PATH="$HOME/srinivasa_workspace/.bin:$PATH"' >> ~/.bashrc
source ~/.bashrc
```

Run the `echo` line only once.

## Commands

| Command | What it does |
|---|---|
| `srinivasa update` | Updates the command and rebuilds the library if needed |
| `srinivasa build file.cpp` | Builds your program into `bin/` next to the file |
| `srinivasa run file.cpp` | Builds it, then runs it from `media/` next to the file |

## Example

Save this as `~/srinivasa_workspace/demo/main.cpp`:

```cpp
#include "srinivasa/srinivasa.hpp"

int main(){
    srn::Screen screen(500, 500, srn::Color(0.2, 0.4, 0.8));
    screen.save("first.png");
    screen.show("Srinivasa");
}
```

```bash
cd ~/srinivasa_workspace
srinivasa run demo/main.cpp
```

A blue window opens, and `first.png` is saved in `demo/media/`.

## Layout

```
Srinivasa/
  include/srinivasa/   public headers
  src/                 library source
  src/internal/        SDL3 and Cairo code
  build.sh             builds the library
  srinivasa.sh         the srinivasa command

srinivasa_workspace/
  .bin/                installed command
  .obj/                object files and libsrinivasa.a
  demo/                one folder per simulation
```

## Notes

- `.cpp` files in `src` and `src/internal` need different names.
- After editing `build.sh`, delete `~/srinivasa_workspace/.obj` and run `srinivasa update`.

## License

MIT, see `LICENSE`. For dependencies, see `THIRD_PARTY_NOTICES.md`.