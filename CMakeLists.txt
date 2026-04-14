cmake_minimum_required(VERSION 3.20)
project(Wallpop)

set(CMAKE_CXX_STANDARD 17)

add_executable(Wallpop WIN32
    main.cpp
    Renderer.cpp
)

target_link_libraries(Wallpop
    d2d1
    dwmapi
    user32
    kernel32
)

target_sources(Wallpop PRIVATE wallpop.manifest)