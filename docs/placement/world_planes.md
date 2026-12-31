---
title: World planes
---

With `at:`, you place a screen primitive somewhere on the screen. With `on:`, you place it in the 3D scene instead, flat on a plane, so it turns with the camera and stays on whatever it is labelling:

```yaml title="deck.yaml"
- image: chart.png
  on: wall              # a plane placed with the T gizmo
  two_sided: true       # also drawn from behind
- formula: \mathbf{n}
  on: {origin: p, u: e1, normal: nor}
```

The name works like a [label](../placement), but for a plane in the scene instead of a position on the screen. Press ```T``` to place the plane with the gizmos.

You can also define the plane yourself, with an origin, a direction in the plane and a normal, as in the second form. `origin`, `u` and `normal` are each three numbers, or the name of a [snippet variable](../../live/snippets), read every frame. The width of the item is the length of `u`. Its proportions are kept.

!!! warning "`on:` takes no other placement"
    The item is in the scene, so it has no position on the screen. You cannot combine `on:` with `at:`, `follow:`, `below:`, `above:`, `right_of:` or `left_of:`.

For `onPlane`, see [pure C++](../../workflow/primitives#world-planes).

<!-- <video src="../../static/world_planes.mp4" muted autoplay loop controls width="100%" >
</video> -->
