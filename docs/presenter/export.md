---
title: Exporting to PDF
---

Slope can render your whole presentation to a PDF, one page per slide. Launch with ``--export`` instead of running the live show:

```
./project_exe --project_path /home/.../slope_project --export
```

This opens no window and writes ``<project_path>/<project name>.pdf``. The project name is the one you gave in the main file, to ``deck.init(...)`` or ``show.init(...)``.

## What is captured

- each slide is captured as if it had been on screen for 10 seconds, so that most animations are finished. Complex animations and GIFs are not captured well (yet)
- the camera goes directly to the view of the slide, without [flying](../../Primitives/camera) to it
- a screenshot of each slide is taken, including the ImGui widgets, then they are all put in the PDF


