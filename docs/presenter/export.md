---
title: Exporting to PDF
---

Slope can render your whole presentation to a PDF, one page per slide. Launch with ``--export`` instead of running the live show:

```
./project_exe --project_path /home/.../slope_project --export
```

This opens no window and writes ``<project_path>/<project name>.pdf``. The project name is the one you gave to ``show.init(...)`` (see the [tutorial](../../tutorial)).

### What is captured

- the clock of every primitive is set to 10 seconds, so that most animations have settled. Complex animations and GIFs are not captured well (yet)
- the camera of the slide is used directly, without any [``flyTo`` flight](../../Primitives/camera)
- a screenshot of each slide is taken, including the ImGui widgets, then they are all put in the PDF with ImageMagick's ``convert``


