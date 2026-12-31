---
title: World to screen tracking
---

A screen primitive can be placed on a moving point rather than at a fixed position. The point is re-read every frame, so a label stays on the object, or on the pixel, it names.

The point can be in the 3D scene, in the world space of a [shader](../../Primitives/Shader/basics#view-the-shaders-world-space), or on the screen.

## A point of the 3D scene

To make a 2D object, for instance a label, follow a 3D object, use the ```screenprimitiveptr->track``` method.

!!! note "```track(const std::function<vec()>& placer,vec2 offset)```"
    - ```const std::function<vec()>& placer``` a function that returns the 3D position to follow. Usually a lambda that captures the object to follow, see the example.
    - ```vec2 offset``` shift on the screen from that point, as a fraction of the screen size (```vec2(0.1,0.2)``` shifts by 10% of the screen width and 20% of the screen height)

### Example

```c++
    auto particle = Point::Add([] (TimeObject t) -> vec {
        float angle = t.inner_time;
        return vec(cos(angle), sin(angle), 0);
    });

    show << particle;

    show << Formula::Add("x")->track([particle] () {return particle->getCurrentPos();}, vec2(0.03,0.03));
```
<video src="../../static/tracking.mp4" muted autoplay loop width="100%" >
</video>

You can also follow a fixed point of the 3D scene:
!!! note "```at(const vec& pos,vec2 offset)```"

## Following a point of a shader

If a shader has a `view:`, slope knows which region of the plane it draws, so a label can follow a point of that region. Use `tracker` to do so:

```c++
fx->setView(vec2(0, 0), 3.2);                   // 3.2 world units above the middle
show << eq->at(fx->tracker(vec2(1, 0)));        // sits on the point z = 1
show << lbl->at(fx->tracker([]{ return Snippet::get("center").v2(); }, vec2(0.025, -0.03)));
```

!!! note "```tracker(const vec2& world, vec2 offset)```, also taking a ```std::function<vec2()>```"

The label stays on the right pixel wherever the shader is placed and whatever its `resolution:`. If the view itself moves (`bindView`), the label follows.

## Deck format

In a deck, use `follow:` for both:

```yaml
- latex: here
  follow: query_point     # a 3D point of the scene, projected every frame
- formula: p
  follow: fx.center       # "center", read in the world space of the shader "fx"
  offset: [0.025, -0.03]  # shifted from that point, in screen units
- latex: the nose
  follow: {object: bunny, vertex: 1520}   # a vertex of a mesh, cloud or curve
```

The name is a [snippet variable](../../live/snippets), a [tunable parameter](../../live/params), or a placer registered with `registerPlacer`. Its number of components says where the point is:

| Components | Meaning |
| --- | --- |
| 3 | a point of the 3D scene, projected to the screen, like `track` above |
| 3, with a `<viewport>.` prefix | the same point, seen in that [viewport](../../Primitives/viewports#a-close-up) |
| 2 | a screen position, `0..1` with `y` up |
| 2, with an `<item>.` prefix | a point of the world space of that shader |

You get an error message if the prefix is not a shader or a viewport, if the shader has no `view:`, if you use a 3D value in the space of a shader, or if the name does not exist. A parameter can have a dot in its name. The part before the dot is a prefix only if an item has that name.

!!! warning "`follow:` takes no `at:`"
    The position of the item comes from the point it follows. Use `offset:` to shift it from that point.
