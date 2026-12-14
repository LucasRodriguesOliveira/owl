# owl (Oliveira Window Layer)

A small C++20 library that opens a Wayland window and gives you a pixel buffer to draw into..

## Requirements

- Linux with a Wayland session (`echo $XDG_SESSION_TYPE` should print `wayland`)
- A C++20 compiler (GCC 13+ or Clang 17+), CMake 3.20+
- libwayland-client 1.26.0 or newer
- On Fedora:

```
sudo dnf install gcc-c++ cmake ninja-build wayland-devel wayland-protocols-devel
```

## Build and run the sample

```
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DOWL_BUILD_SAMPLES=ON
cmake --build build
./build/bin/Square
```

Ninja is optional (which you probably know at this point), choose the best option for your environment.

| Option                  | Default | Meaning                                              |
|-------------------------|---------|------------------------------------------------------|
| `OWL_BUILD_SAMPLES`     | `OFF`   | Build the programs in `samples/`                     |
| `CMAKE_BUILD_TYPE`      | (none)  | Use `Debug` while developing (gives `gdb` line info) |

## Samples
- `Square`: draws a red square
- `Keyboard`: prints W/A/S/D presses, Esc closes

## Using owl

```cpp
// std
#include <cstdlib> // EXIT_SUCCESS

#include "owl.hpp"

int main() {
  owl::Run(400, 400, [](owl::platform::Window& window){
    for (int x{}; x < 50; x++) {
      for (int y{}; y < 50; y++) {
        window.Draw(100 + x, 100 + y, owl::gfx::COLOR_RED);
      }
    }
  });

  return EXIT_SUCCESS;
}
```

`owl::Run(width, height, fn)` opens the window and calls `fn(window)` once per frame until the
window is closed.

Things to know:

- **Redraw everything every frame.** owl alternates between two buffers, so what you drew last
  frame is not there on this one.
- **Frames are paced by the compositor** (about once per screen refresh). The loop sleeps in
  between, so an idle window uses almost no CPU.
- `window.width` and `window.height` hold the current size. The window can be resized by the
  user, so read them each frame.
- `window.Draw(x, y, color)` ignores pixels outside the window.
- `window.Close()` ends the loop after the current frame.
- Errors (no compositor, missing protocol, lost connection) are thrown as exceptions.

## Input
```cpp
owl::Run(400, 400, [](owl::platform::Window& window) {
  auto& input{ window.GetInput() };

  if (input.Key(KEY_ESC).pressed)     window.Close();
  if (input.Button(BTN_LEFT).pressed) { /* input.mousePos.first, input.mousePos.second */ }
});
```
- Key codes are Linux evdev codes from `<linux/input-event-codes.h>` (`KEY_A`, `BTN_LEFT`, ...).
- `pressed` and `released` are true for one frame; `held` is true while down.
- Keys are physical keys, independent of keyboard layout.
- `mousePos` is in window pixels.

## Using owl from another CMake project

owl is header-only for now. Add it as a subdirectory and link the target:

```cmake
add_subdirectory(path/to/owl owl)
target_link_libraries(my_app PRIVATE owl::owl)
```

The include directory is `src/`, so `#include <owl.hpp>` works. owl also generates the
xdg-shell protocol code at build time and links libwayland-client for you.

## Layout

```
CMakeLists.txt     project settings, Wayland dependencies, protocol generation
src/               the library (headers), organised by layer
  core/            basic types
  gfx/             pixel types
  platform/        everything that talks to Wayland: connection, registry, window
  owl.hpp          the simple entry point (owl::Run)
samples/           small programs showing how to use owl
```

## Troubleshooting

- `Failed to connect to Wayland compositor`: you are not in a Wayland session, or
  `WAYLAND_DISPLAY` is not set (an X11 session will not work).
- `wayland-protocols not found` or `xdg-shell.xml not found` at configure time: install
  `wayland-protocols-devel`.
- A crash: build with `-DCMAKE_BUILD_TYPE=Debug`, run under `gdb`, and type `bt` at the crash
  to get a backtrace with file names and line numbers.

## Credits

Inspired by Javidx9's videos (OneLoneCoder). No code from his projects is included in owl.
