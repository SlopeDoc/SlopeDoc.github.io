---
title: World planes
---

`at` puts a screen primitive somewhere on the screen. `onPlane` puts it in the 3D scene instead, flat on a plane, so it turns with the camera and stays on whatever it is labelling.

```cpp
show << Formula::Add("\\mathbf{n}")->onPlane("wall");
```

The name works like a [persistent label](../persistant_placement), but for a plane in the scene instead of a position on the screen. Press ```T``` to place the plane with the gizmos.

### Explicit construction

You can also define the plane yourself, with an origin, a direction in the plane and a normal:

!!! note "```onPlane(const vec& origin,const vec& u,const vec& normal,scalar alpha = 1)```"
    The width of the item is the length of ```u```. Its proportions are kept.

```cpp
show << fig->onPlane(vec(0,0,0), vec(0.6,0,0), vec(0,0,1));
```

## Deck format

In a deck, use `on:` for both.

```yaml
- image: chart.png
  on: wall              # a plane placed with the T gizmo
  two_sided: true       # also drawn from behind
- formula: \mathbf{n}
  on: {origin: p, u: e1, normal: nor}
```

In the second form, `origin`, `u` and `normal` are each three numbers, or the name of a [snippet variable](../../live/snippets), read every frame.

!!! warning "`on:` takes no other placement"
    The item is in the scene, so it has no position on the screen. You cannot combine `on:` with `at:`, `follow:`, `below:`, `above:`, `right_of:` or `left_of:`.

<!-- <video src="../../static/world_planes.mp4" muted autoplay loop controls width="100%" >
</video> -->
