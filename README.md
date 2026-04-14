# 🔥 wallpop

> no-cap live wallpaper engine for Windows. built different. Direct2D powered. lowkey the lightest wallpaper app fr fr.

## stack
- C++17
- Win32 API
- Direct2D (GPU accelerated)

## how to build
```bash
mkdir build && cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

## how it works
- finds the `WorkerW` window behind your desktop icons
- embeds itself as a child window — no hacks, no injections
- renders at 30fps using Direct2D with a frame limiter + `Sleep()` to keep CPU chill
- bouncing ball demo included — swap `Renderer.cpp` with your own animation

## features
- ⚡ super low CPU/GPU usage
- 🎯 frame limiter (default 30fps, easy to change)
- 🖥️ DPI aware (PerMonitorV2)
- 🧹 clean resource management

## customize
edit `Renderer.cpp` to build your own animation. particles, shaders, clocks — go crazy.
