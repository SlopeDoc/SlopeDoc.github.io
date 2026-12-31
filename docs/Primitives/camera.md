---
title: Camera placement
---

You keep the usual mouse control of polyscope over the camera while the slides run.

Just as for text, setting the camera programmatically would be very unpleasant. Hence, when creating your slides, you can save at any time the current 
state of the camera, by pressing ```C```, under a key name (must be unique), which can then be loaded in the deck:

```yaml title="deck.yaml"
- camera: side_view     # the view saved in views/side_view.json
  fly: true             # fly to it instead of cutting (default: false)
  follow: tip           # keep a moving 3D point at the center of the view
  in: left              # the camera of a viewport instead of the full scene
```

<video src="../../static/save_cam.mp4" muted autoplay loop controls width="100%" >
</video>

A `camera:` item takes no placement. It moves the camera and draws nothing
on the slide. For `in:`, see [viewports](../viewports#cameras).

## In C++

You only need it in [pure C++](../../workflow/primitives#camera) slides.

??? note "```CameraView::Add(std::string key, bool flyTo = false)```"
    With `flyTo`, the camera flies smoothly to the new view.
