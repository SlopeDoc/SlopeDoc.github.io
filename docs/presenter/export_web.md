---
title: Exporting to a web page
---

Sharing slides made with slope used to be complicated, but now it's over! You can run the show on a webpage, with shaders and polyscope still running!

Run your project with `--export_web` to turn it into a web page. [Here is an example](https://baptiste-genest.github.io/slides/GPGP.html).

```
./project_exe --project_path /home/.../slope_project --export_web
```

It writes `project_exe.html` in the current folder. If the page is larger than 50 MB, it writes a folder `project_exe_web/` instead, which only opens from a web server.

It works for C++ decks only, not for [Python](../deck/python.md) decks.

The export needs [Emscripten](https://github.com/emscripten-core/emsdk). If Emscripten is missing, the export prints the commands to install it. The first export takes a few minutes.

!!! warning "The whole project folder goes in the page"
    Files that no slide uses are exported too, and anyone who has the page can extract them. If the deck uses a file from outside the folder, the export stops.

## What the reader can do

The arrow keys, ``Tab`` (slide menu) and ``A`` ([tunable parameters](../live/params.md)) work as usual, and buttons appear when the mouse moves. The editor, hot reload and placement tools are off.

## What will not show

The export ends with a list of what will not show in the page:

- [webcams](../Primitives/video.md#webcam)
- videos other than mp4, mov, webm and gif
- shaders that WebGL does not accept, which are those with storage buffers (`std430`), or that multiply an `int` variable by a float without writing `float(n)`

