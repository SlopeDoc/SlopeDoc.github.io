---
title: Snippet objects
---

If you want to create curves and surfaces from functions, write them in lua [snippets](../../live/snippets), so you can tune their shapes while the show runs. Here is a surface, a curve drawn on it, and a point moving on the curve:

<video src="../../static/snippet_objects.mp4" muted autoplay loop width="100%" >
</video>

## Surfaces

A surface is a function that takes a `vec2` and returns a `vec3`. It can change over time:

```lua title="snippets.lua"
--- wave
return function(uv)
  local z = 0.15 * math.sin(3 * uv.x + t.from_begin) * math.cos(3 * uv.y)
  return vec3(uv.x, uv.y, z)
end
```

```yaml title="deck.yaml"
- surface: wave
  u: [-1, 1]            # the parameter domain, [0,1] by default
  v: [-1, 1]
  resolution: 96        # its grid, or [96, 48] for a different size in u and v
  at: wave_transform    # a persistent transform, as for a mesh
```

If the function is periodic, as for a torus, add `closed: [true, true]` to weld the seams in `u` and `v`.

If you edit the domain or the resolution, the surface changes immediately, so you can tune the grid while the show runs.

## Curves

A curve works in the same way, but its function takes one number and returns a `vec3`. It can call the function of another snippet, here to stay on the wave:

```lua title="snippets.lua"
--- loop
return function(s)
  return wave(vec2(0.7 * math.cos(s), 0.7 * math.sin(s)))
end
```

```yaml title="deck.yaml"
- curve: loop
  u: [0, 6.2832]
  resolution: 400       # nodes along the segment, 200 by default
  closed: true          # joins the last node back to the first
  radius: 0.01          # left to polyscope when omitted
```

## Points

A point follows a snippet variable, or stays at a position in the scene:

```lua title="snippets.lua"
--- ball
return loop(t.from_begin)
```

```yaml title="deck.yaml"
- point: ball           # follows the variable "ball"
- point: [0, 0, 1]
  radius: 0.02
```

## In C++

The same objects can be created in C++, for instance to give them an [updater](../Animation), then [registered](../../deck/objects).

??? note "```SnippetSurface::Add(const std::string& fn,int resolution = 64)```, also taking a ```Spec```"
    The ```Spec``` has the same fields as the deck format: ```fn```, ```u```, ```v```, ```res_u```, ```res_v```, ```closed_u```, ```closed_v``` and ```smooth```.

??? note "```SnippetCurve::Add(const std::string& fn,int resolution = 200)```, also taking a ```Spec```"
    The ```Spec``` has the same fields as the deck format, as for a surface.

