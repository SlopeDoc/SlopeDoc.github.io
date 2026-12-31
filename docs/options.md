---
title: Paths, Caches & Options
---

### Main paths

In order to simplify resource fetching and relative paths, multiple paths must be carefully set, either via CLI or in the main if needed:
!!! note "```std::string ProjectPath```"
    path from the executable to the project folder. It ***must*** be set on the command line:
    ```
    ./project_exe --project_path /home/.../slope_project
    ```
??? note "```std::string ProjectDataPath```"
    the folder where data is read from, ```ProjectPath``` by default. When you load a file with a relative path, the path starts from this folder.
??? note "```std::string CachePath```"
    Where to store the files slope generates, like latex images. By default, the folder ```slope_cache``` next to the program.
!!! note "```std::string ProjectViewsPath```"
    Where to store what you save while running, like [persistent positions](../placement/persistant_placement) or [camera views](../Primitives/camera). By default, slope creates a ```views``` folder in the ```ProjectPath```, so that you can commit it to git for instance.

You can set some other important variables in the main file.

### Paths to dependencies

Slope finds ```pdflatex```, ImageMagick, Ghostscript, ```ffmpeg``` and ```ffprobe``` automatically, even if you install them after the build. If one is not found, give its path with an environment variable: ```SLOPE_PDFLATEX```, ```SLOPE_MAGICK```, ```SLOPE_GHOSTSCRIPT```, ```SLOPE_FFMPEG``` or ```SLOPE_FFPROBE```.

You can also set them in the main file:
!!! note "```std::string PathToPDFLATEX```"
!!! note "```std::string PathToCONVERT```"
!!! note "```std::string PathToGHOSTSCRIPT```"
!!! note "```std::string PathToFFMPEG```"
    Only used by the [Video and Webcam](../Primitives/video) primitives.
!!! note "```std::string PathToFFPROBE```"
    Reads a clip's size, frame rate and duration before playing it.

### Screen resolution

All coordinates in slope are relative to the screen size. To match your screen, set the resolution on the command line, or with global variables:

```
./project_exe --project_path /home/.../slope_project --resolution 500x800
```

!!! note "```size_t ScreenResolutionWidth```"
!!! note "```size_t ScreenResolutionHeight```"

### Command line

| Flag | Effect |
| --- | --- |
| ``--project_path <dir>`` | the project folder, required |
| ``--data_path <dir>`` | where data is fetched from, the project path by default |
| ``--resolution WxH`` | window size, ``1920x1080`` by default |
| ``--export`` | render the deck to a PDF and quit, see [exporting](presenter/export.md) |
| ``--export_transitions <n>`` | the same, with ``n`` extra images taken during each slide change |
| ``--export_web`` | turn the deck into a web page and quit, see [exporting to a web page](presenter/export_web.md) |
| ``--shot <i>`` | draw slide ``i`` (from 0) to ``slope_cache/shots/slide_<i>.png`` with a ``status.json`` (titles, errors) and quit, with no window |
| ``--shot <i>@t1,t2,...`` | the same slide at these seconds after the slide change, side by side |
| ``--shot 1,3,5``, ``--shot 2-6``, ``--shot all`` | one image for each of these slides, and ``sheet.png`` with all of them side by side |
| ``--shot_dir <folder>`` | write the images of ``--shot`` and ``status.json`` in this folder |
| ``--record`` | render the deck to an mp4 and quit, see [recording](presenter/record.md) |
| ``--fps <n>`` | frame rate of a recording, ``30`` by default |
| ``--record_dwell <s>`` | seconds each slide is held after its transition while recording, ``2`` by default |
| ``--check_labels`` | at startup, report the anchor labels that are unused, duplicated, or left at their default position |
| ``--rehearse`` | start with [rehearsal timings](presenter/timings.md) on |
| ``--no_slide_numbers`` | hide the slide counter |
| ``--auto-suggest`` | copy ``at: <free label>`` to the clipboard every time the deck is saved, see [naming a new item](placement/persistant_placement.md#a-name-for-a-new-item) |
| ``--clear_cache`` | empty the latex cache before starting |
| ``--ignore_cache`` | rebuild everything without emptying the caches |
| ``--seed <n>`` | fix the random seed |
