---
title: Build & CMake Integration
---

Slope is designed to be easily integrated on top of any cmake project in order to merge scientific code and your presentations! For a Python talk, you don't need CMake, see [Python decks](../deck/python).

=== "In CMakeLists.txt"
    
    ```cmake linenums="1"
    cmake_minimum_required(VERSION 3.14)
    project(slope_project)
        
    list(APPEND CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake)

    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    
    include(slope)
    
    add_executable(slope_project slides.cpp )
    target_link_libraries(slope_project slope)
    ```
=== "FetchContent file"

    ```cmake title="cmake/slope.cmake" linenums="1"
    include(FetchContent)
    FetchContent_Declare(
      slope
      GIT_REPOSITORY https://github.com/baptiste-genest/slope.git
      GIT_TAG {{ slope_tag }}
    )
    FetchContent_MakeAvailable(slope)
    ```

## Dependencies

- the same as [Polyscope](https://polyscope.run/about/dependencies/)
- Imagick (```convert``` command) : Make sure that it is allowed to convert pdf to png, see [here](https://stackoverflow.com/a/53180170).
- [Ghostscript](https://ghostscript.com/), which Imagick uses to read the pdf of the formulas.
- ```pdflatex```
- ```ffmpeg``` and ```ffprobe```, optional, only for the [Video and Webcam](../Primitives/video) primitives.

Slope finds these programs by itself. If it does not, give their [paths](../options#paths-to-dependencies).

On a Debian or Ubuntu machine, ```ffmpeg``` provides both tools and
```imagemagick``` provides ```convert```:


```
sudo apt-get update
sudo apt-get install -y build-essential cmake git xorg-dev libglu1-mesa-dev libgl1-mesa-dev libegl-dev libgl1-mesa-dri imagemagick ghostscript texlive-latex-base texlive-latex-extra texlive-latex-recommended texlive-fonts-recommended ffmpeg
```


## Code syntax highlighting

[Code](../Primitives/code) is highlighted by tree-sitter, which cmake fetches like
the other dependencies. Each language has its own grammar, compiled only once (this takes roughly 1 minute).

**python, glsl, cpp and yaml** are built by default. Use `SLOPE_LANGUAGES` to build
fewer of them. If the list is empty, code is drawn as plain text. Use `SLOPE_EXTRA_LANGUAGES`
to add any grammar repository that has a `src/parser.c` and a `queries/highlights.scm`,
written as `name|repo|tag|extensions`:

```cmake
set(SLOPE_LANGUAGES python glsl CACHE STRING "")
set(SLOPE_EXTRA_LANGUAGES "rust|tree-sitter/tree-sitter-rust|v0.23.2|rs" CACHE STRING "")
```

Both are cache variables. Set them before the first configure, or pass
`cmake -DSLOPE_LANGUAGES="python;glsl" .` to a build directory that already exists. The
highlight queries are installed with the library, under `share/slope/queries`.

## Build and run !

```
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j
./exe --project_path /path/to/your/project/folder
```
