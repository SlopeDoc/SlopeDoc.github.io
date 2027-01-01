---
title: World to screen tracking
---

A screen primitive can be placed on a moving point rather than at a fixed position. A label then stays on the object it names, even when the object or the camera moves.

<video src="../../static/tracking.mp4" muted autoplay loop width="100%" >
</video>

In a deck, use `follow:`

```yaml title="deck.yaml"
- latex: here
  follow: query_point     # a 3D point of the scene, projected every frame
- formula: p
  follow: fx.center       # "center", read in the world space of the shader "fx"
  offset: [0.025, -0.03]  # shifted from that point, in screen units
- latex: the nose
  follow: {object: bunny, vertex: 1520}   # a vertex of a mesh, cloud or curve
```

The name is a [snippet variable](../../live/snippets), a [tunable parameter](../../live/params), or a [function written in C++/Python](#in-cpython). It can be a point of the scene or of the screen:

| Value | Where the item goes |
| --- | --- |
| 3 numbers | on this point of the 3D scene |
| 3 numbers, with `<viewport>.` before the name | on the same point, seen in that [viewport](../../Primitives/viewports#a-close-up) |
| 2 numbers | at this position on the screen, `0..1` with `y` up |
| 2 numbers, with `<shader>.` before the name | on this [point of the shader](#following-a-point-of-a-shader) |

??? note "If the item is not placed"
    You get an error message if the name does not exist, if the part before the dot is not a shader or a viewport, if the shader has no `view:`, or if you use a 3D point in a shader. A parameter can also have a dot in its name. The part before the dot counts as an item only if an item has that name.

!!! warning "`follow:` takes no `at:`"
    The position of the item comes from the point it follows. Use `offset:` to shift it from that point.

## Following a point of a shader

If a shader has a [`view:`](../../Primitives/Shader/basics#view-the-shaders-world-space), a label can follow a point of what it draws. Here, a snippet moves the center of a circle drawn by a shader, and the label `c` follows this center:

```lua title="snippets.lua"
--- center
return vec2(math.cos(t.from_begin), math.sin(t.from_begin))
```

```yaml title="deck.yaml"
- shader: circle.frag
  id: fx
  at: CENTER
  view: {half: 2}         # the shader shows y from -2 to 2
  uniforms:
    - center              # the shader reads the snippet "center"
- formula: c
  follow: fx.center       # the same point, in the view of "fx"
```

```glsl title="circle.frag"
uniform vec2 center;

void main() {
    float d = length(iWorld() - center);   // iWorld() is the position in the view
    fragColor = vec4(0.2, 0.5, 0.8, d < 0.3 ? 1. : 0.);
}
```

The label stays on this point when you move or resize the shader, and when the view itself moves.

## In C++/Python

To follow a point computed in C++/Python, register the point and follow its vertex 0:

=== "C++"

    ```c++ title="main.cpp"
    auto particle = Point::Add([] (TimeObject t) -> vec {
        float angle = t.inner_time;
        return vec(cos(angle), sin(angle), 0);
    });

    deck.registerObject("particle", particle);
    ```

=== "Python"

    ```python title="talk.py"
    def position(t):
        angle = t.inner_time
        return np.cos(angle), np.sin(angle), 0

    particle = slope.Point.Add(position)
    deck.registerObject("particle", particle)
    ```

```yaml title="deck.yaml"
- object: particle
- formula: x
  follow: {object: particle, vertex: 0}
  offset: [0.03, 0.03]
```

A placer is a function that returns a position on the screen, `deck.registerPlacer("cursor", []{ return my_position(); })`, or `deck.registerPlacer("cursor", my_position)` in Python. For `track` and `tracker`, see [pure C++](../../workflow/primitives#tracking).
