# Changelog

All notable changes to Srinivasa are listed here. Versions before 1.0 are prototypes and may change the API freely.

## [Unreleased]

## [0.0.3] - 2026-12-14

### Added
- `screenConfig` class holding width, height and scale, with validation.
- `update()` functions and getters on `Color`, `Point` and `PixelPoint`.
- `CairoSurface::getWidth()` and `getHeight()`, so the surface is the single source of truth for its size.
- New `Screen` constructors taking a `screenConfig`, and `Screen::updateOrigin(double, double)` and `Screen::updateColor(double, double, double, double)`.

### Changed
- **Breaking:** `Point`, `PixelPoint` and `Color` are now classes with private members. Use `getX()`, `getY()`, `getR()`, `getG()`, `getB()`, `getA()` instead of reading the members directly.
- **Breaking:** invalid values throw `std::invalid_argument` (NaN, infinity, non-positive sizes or scale). Colors slightly out of range are clamped to 0 to 1, with a warning printed for large errors.
- **Breaking:** the argument order of `Screen(width, height, scale, origin, color)` changed. The old order was `(width, height, origin, scale, color)`.
- **Breaking:** `coordinates.hpp` was split into `point.hpp` and `pixelPoint.hpp`. Including `srinivasa/srinivasa.hpp` still works.
- `show()`, `save()` and the SDL and Cairo wrappers now return `bool` instead of failing silently, and clean up after partial failures.
- `toPoint()`, `toPixel()`, `show()`, `save()` and `surfaceReady()` are now `const`.
- `Renderer` no longer stores its own width, height or color.
- Default `Screen` origin is the center of the screen.
- Screen constructors now delegate to a single main constructor.

### Fixed
- Window width and height were swapped inside the SDL wrapper, which broke non-square screens.

## [0.0.2] - 2026-12-10

### Changed
- All Cairo and SDL calls moved out of `Renderer` into their own wrapper classes, which own and clean up their own pointers.
- SDL is initialized and quit using a reference count.

## [0.0.1] - 2026-12-09

### Added
- First prototype: create a colored screen, show it in a window and export it as PNG.
- CMake build, README, MIT license.

[Unreleased]: https://github.com/rohit-parmar93/Srinivasa/compare/v0.0.3...HEAD
[0.0.3]: https://github.com/rohit-parmar93/Srinivasa/compare/v0.0.2...v0.0.3
[0.0.2]: https://github.com/rohit-parmar93/Srinivasa/compare/v0.0.1...v0.0.2
[0.0.1]: https://github.com/rohit-parmar93/Srinivasa/releases/tag/v0.0.1
