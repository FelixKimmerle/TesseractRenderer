# Tesseract Renderer

A small renderer for a rotating tesseract, the 4D version of a cube. I wrote it in high school to learn how 4D rotation and projection work, using my own small `Vector` and `Matrix` classes and [SFML](https://www.sfml-dev.org/) for drawing.

![Rotating tesseract](images/tesseract.gif)

| Start position | Rotated |
| :---: | :---: |
| ![Tesseract seen straight on, as a cube inside a cube](images/tesseract-start.png) | ![Tesseract rotated in the XY and ZW planes](images/tesseract-rotated.png) |

## How it works

The 16 vertices of the tesseract are the points `(±1, ±1, ±1, ±1)`. Every frame:

1. **4D rotation:** each vertex is rotated in the XY plane and in the ZW plane at the same time. The ZW rotation is what makes the inner and outer cube turn inside out.
2. **4D → 3D:** perspective projection along the `w` axis. Points with a larger `w` come out larger, so the cube at `w = 1` looks like the outer cube and the one at `w = -1` like the inner cube.
3. **3D → 2D:** the 3D points are rotated to set the camera angle, moved away from the camera, and then projected with a perspective projection matrix.
4. The 32 edges are drawn as thick lines, with a dot for each vertex.

## Building

The build system is [nobcpp](https://github.com/FelixKimmerle/nobcpp), a single header in this repository. You need a C++20 compiler (the renderer itself is C++17), CMake and git. [SFML 3](https://www.sfml-dev.org/) is downloaded and built automatically, so you don't need to install it yourself.

On Linux, SFML needs a few system development packages. SFML's Linux backend is X11-only, so these are X11 *client* libraries (not an X server). On Wayland the app runs through XWayland, which GNOME, KDE and most other compositors provide out of the box.

```bash
# Debian / Ubuntu
sudo apt install libxrandr-dev libxcursor-dev libxi-dev libudev-dev libgl1-mesa-dev
```

```bash
# Arch Linux
sudo pacman -S libxrandr libxcursor libxi systemd-libs mesa
```

Then build:

```bash
c++ -std=c++20 -o nobcpp nobcpp.cpp   # once, it rebuilds itself afterwards
./nobcpp release                      # builds build/release/TesseractRenderer
```

The first build takes a while because it clones and builds SFML.

## Usage

```bash
./build/release/TesseractRenderer
```

| Key | Action |
| --- | --- |
| `Space` | Pause / resume the rotation |
| `Esc` | Quit |

## Project structure

```
main.cpp        tesseract vertices and edges, rotation, projection and the render loop
Matrix.hpp      generic matrix class (multiplication, conversion from/to vectors)
Vector.hpp      generic vector class
ThickLine.hpp   SFML drawable for lines thicker than one pixel
```
