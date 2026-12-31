---
title: Recording a video
---

If you want to export the animations in a talk as a video, or want it to play in a loop
at a poster session, `--record` renders the whole deck to an mp4, transitions
included.

```
./project_exe --project_path /home/.../slope_project --record
```

It runs without any interaction and writes `<project_path>/<project name>.mp4`. After each
transition, the slide stays on screen for a few seconds with its animations running.

| Flag | Effect | Default |
| --- | --- | --- |
| `--record` | render the deck to an mp4 and quit | |
| `--fps <n>` | frame rate of the video | 30 |
| `--record_dwell <s>` | seconds each slide is held after its transition | 2 |

The video needs [`ffmpeg`](../../options#paths-to-dependencies). As in a [PDF export](../export),
the [camera](../../Primitives/camera) goes directly to the view of the slide, without flying to it.


