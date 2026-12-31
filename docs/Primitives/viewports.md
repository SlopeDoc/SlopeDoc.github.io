---
title: Viewports
---

Sometimes you have a lot to say and it does not fit in a single scene, so let's split!

You can display several objects side by side, show the same object from several points of view, or add a close-up panel next to the scene. 
To do so, place your 3D objects in viewports. A viewport is a part of the slide with its own 3D view.

=== "Video"

    <video src="../../static/viewports.mp4" muted autoplay loop controls width="100%" >
    </video>

=== "Live slides"

    <iframe src="../../static/web/viewports.html" title="viewports slides" loading="lazy" allowfullscreen
            style="width: 100%; aspect-ratio: 16/9; border: 0; display: block"></iframe>

    Turn the camera with the mouse, and change slide with the arrow keys.

## Side by side

```yaml
- mesh: noisy.obj
  in: before              # a new name creates the viewport
- mesh: smooth.obj
  in: after
- camera: compare         # a view saved with C
  in: [before, after]     # the two views turn together
- latex: before
  below: before           # a viewport can be used like any screen item
```

A viewport is placed at the [label](../../placement/persistant_placement) that has its name.

`in:` works on every 3D object, and on `object:` items too:

| | The object is shown in |
| --- | --- |
| no `in:` | the full scene |
| `in: left` | the viewport `left` |
| `in: [main, left]` | the full scene, which is always called `main`, and the viewport `left` |

An object has the same position, color and opacity in all its viewports. To show two versions of a mesh, add two meshes.

## Placing a viewport

| Key / mouse | Action |
| --- | --- |
| ``Ctrl`` + left click, then drag | Move the viewport |
| mouse wheel, after ``Ctrl`` + left click | Scale it |
| ``B``, then drag a border or a corner | Change its width and height. Press ``B`` again to hide the borders |
| drag or mouse wheel inside | Turn or zoom its camera |
| ``C`` with the mouse over it | Save its camera |
| ``Ctrl`` + ``S`` | Save its place and its size |

## Cameras

If you press ``C`` over the viewport `left`, slope proposes the name `left` for the view. The viewport then uses this view every time. Without a saved view, the camera shows all the objects of the viewport.

You can also choose the view in the deck, as for the [camera](../camera#deck-format) of the full scene:

```yaml
- camera: side
  in: left
  fly: 2                  # only the camera of "left" moves
```

With `follow:`, the camera keeps a moving point at the center of the view:

```yaml
- camera: close
  in: close
  follow: ball            # a 3D parameter, a snippet variable, or {object: bunny, vertex: 12}
```

You can still turn and zoom with the mouse.

## Making room in the scene

To show something next to the scene in the middle of a slide, move `main`:

```yaml
- mesh: bunny.obj
- step
- viewport: main          # the scene moves to the label "scene_left"
  at: scene_left
- mesh: dragon.obj
  in: right
- step
- remove: right
- viewport: main          # without "at:", the scene takes the whole slide again
```

## A close-up

Show an object in the full scene and in a viewport placed on top of it. A text or an arrow can follow a point seen in the viewport:

```yaml
- mesh: bunny.obj
  id: bunny
  in: [main, detail]
- viewport: detail
  color: "#444444"        # a line around the viewport
- latex: ear
  id: ear
  follow: {object: bunny, vertex: 1520, in: detail}
  offset: [0, -0.1]
- arrow:
    from: ear
    to: {follow: {object: bunny, vertex: 1520, in: detail}}
```

For a parameter or a snippet variable `tip`, write `follow: detail.tip`.

## Settings

Write a `- viewport:` item only if you want to change one of these settings:

| Key | | Default |
| --- | --- | --- |
| `at` | a label, or `[x, y]` | the label that has its name |
| `resolution` | size in pixels, only with `at: [x, y]`. The slide is 1080 pixels high | [864, 756] |
| `background` | color behind the objects | the background of the slide |
| `color` | color of the line around the viewport | no line |
| `thickness` | width of the line, in pixels | 3 |
| `depth` | a viewport with a larger number is in front. Text and images are always in front of viewports | 0 |

Each viewport shows the [shadows](../shadows) of its own objects. A shader that reads the 3D camera uses the camera of the full scene.

## In C++ and Python

```c++
auto left = Viewport::Add("left");
show << In(left, bunny->at("bunny_spot"));
show << In({Viewport::Main(), left}, dragon);
show << In(left, CameraView::Add("side", true));
show << Viewport::Main()->at("scene_left");
```

In a deck, write `in:` under the `object:` item. You only need `In` to place the parts of a group in different viewports. In Python, it takes the names of the viewports:

```python
group << slope.In("left", bunny) << slope.In(["main", "right"], dragon)
```
