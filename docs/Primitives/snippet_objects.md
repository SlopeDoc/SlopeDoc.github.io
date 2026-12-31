---
title: Snippet objects
---

If you want to create curves and surfaces from functions, write them in lua [snippets](../../live/snippets), so you can tune their shapes while the show runs.

## Surfaces

A surface is a function that takes a `vec2` and returns a `vec3`. It can change over time:

```lua title="snippets.lua"
--- wave
return function(uv)
  return vec3(uv.x, uv.y, 0.2 * math.sin(6 * uv.x + t.from_begin))
end
```

```yaml title="deck.yaml"
- surface: wave
  u: [0, 6.2832]        # the parameter domain, [0,1] by default
  v: [0, 6.2832]
  resolution: [96, 48]  # its grid, a single number for a square one
  closed: [true, true]  # welds the seam of a periodic domain
  at: wave_transform    # a persistent transform, as for a mesh
```

If you edit the domain or the resolution, the surface changes immediately, so you can tune the grid while the show runs.

## Curves

A curve works in the same way, but its function takes one number and returns a `vec3`:

```lua title="snippets.lua"
--- helix
return function(s)
  return vec3(math.cos(s + t.from_begin), math.sin(s + t.from_begin), 0.15 * s)
end
```

```yaml title="deck.yaml"
- curve: helix
  u: [0, 12.566]
  resolution: 400       # nodes along the segment, 200 by default
  closed: false         # true joins the last node back to the first
  radius: 0.01          # left to polyscope when omitted
```

## Points

A point follows a snippet variable, or stays at a position in the scene:

```yaml title="deck.yaml"
- point: apex           # follows the variable "apex"
- point: [0, 0, 1]
  radius: 0.02
```

## In C++

The same objects can be created in C++, for instance to give them an [updater](../Animation), then [registered](../../deck/objects).

??? note "```SnippetSurface::Add(const std::string& fn,int resolution = 64)```, also taking a ```Spec```"
    The ```Spec``` has the same fields as the deck format: ```fn```, ```u```, ```v```, ```res_u```, ```res_v```, ```closed_u```, ```closed_v``` and ```smooth```.

??? note "```SnippetCurve::Add(const std::string& fn,int resolution = 200)```, also taking a ```Spec```"
    The ```Spec``` has the same fields as the deck format, as for a surface.

<!-- <video src="../../static/snippet_objects.mp4" muted autoplay loop controls width="100%" >
</video> -->
