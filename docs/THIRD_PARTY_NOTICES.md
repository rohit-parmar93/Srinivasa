# Third-party notices

Srinivasa uses the software below. None of its source code or binaries are
included in this project, and each remains under its own license.

## Linked libraries

| Library | Used for | License | Website |
|---|---|---|---|
| SDL3 | Window and display | zlib | https://libsdl.org |
| Cairo | 2D drawing and PNG output | LGPL 2.1 or MPL 1.1 | https://cairographics.org |

## External programs

These are run as separate programs and are not linked into the library.

| Program | Used for | License | Website |
|---|---|---|---|
| FFmpeg | Making videos from frames | LGPL 2.1 or later; some builds are GPL | https://ffmpeg.org |
| OpenH264 (used by FFmpeg) | H.264 encoding | BSD 2-Clause | https://www.openh264.org |

H.264 is covered by patents, which the source license of an encoder does not
necessarily grant. If you distribute these libraries or programs, follow the
terms of their licenses.
