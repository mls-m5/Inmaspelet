A space game
------


Installation
----------
dependencies linux

sudo apt-get install libsdl2-dev libsdl2-image-dev 

build:

make

Controls: W, A, S, D move the ship, space fires, Escape quits.

Building with CMake
----------

CMake is now the documented way to build (the Makefile and the Xcode
project are kept). It needs SDL2, SDL2_image and OpenGL:

    cmake -S . -B build
    cmake --build build
    cd build && ./Inmaspelet

The build copies `data/` next to the program; the game loads
`data/*.png` from the current directory.

For the web, with Emscripten:

    emcmake cmake -S . -B build-web
    cmake --build build-web

This gives `build-web/Inmaspelet.html` with `data/` preloaded. Set
`-DWEB_SHELL_FILE=<file>` to use another Emscripten shell page.

Status
----------

* An early start (2014): a ship that moves and fires, and one rock. There
  is no collision, score or end (see the list above).
* The images and shots were drawn with fixed-function OpenGL
  (`glBegin`, `glRotated`, ...), which OpenGL ES 2 and WebGL do not have.
  They are now drawn with a small shader (`drawShape` in `draw.cpp`), and
  images are uploaded as RGBA. The picture is the same as before.
* One difference: `Projectile::draw` called `glLoadIdentity` and left its
  scaling of 0.01 in the matrix, so after the first shot the ship and the
  rock were drawn at 1/100 of their size and disappeared. With the shader
  every shape gets its own transform, so they stay visible.
* Native: builds with current gcc and clang and runs (tested under Xvfb).
* The ship is drawn as large as the window (it is drawn over -1..1 with
  scale 1), and the rock starts at the top edge and falls out at the
  bottom after about four seconds; that is how the game was.
* Web: the main loop runs through `emscripten_set_main_loop` (30 frames a
  second, about as fast as the native loop), and the window is 512 x 512
  instead of 1024 x 1024 so that it fits on the page.
