---
title: Python decks
---

<video src="../../static/live_python.mp4" muted autoplay loop playsinline width="100%"></video>

Many people, in geometry and elsewhere, use Python, so here it is! 

The yaml format is exactly the same, but you register the objects of the deck from a Python script instead of C++.
This has the ***huge*** advantage that there is nothing to recompile, and even the animations are hot-reloaded!

It is also super easy to install:

```
pip install slope-slides
```

The module is imported as `slope`. You need LaTeX, ImageMagick, Ghostscript and ffmpeg, as for a C++ project, see [dependencies](../../cmake#dependencies).

## A minimal Python deck

```python title="talk.py"
import numpy as np
import slope

deck = slope.DeckLoader()
deck.init("my_talk", "deck.yaml")

bunny = slope.Mesh.Add("bunny.obj")
bunny.normalize()
V = bunny.getVertices()
V_flat = V * [1, 0.2, 1]

def animate(t):
    a = t.duringKeyframe("flatten")
    bunny.updateMesh((1 - a) * V + a * V_flat)

bunny.updater = animate
deck.registerObject("bunny", bunny)
deck.run()
```

```yaml title="deck.yaml"
slides:
  - frame:
      - title: A bunny, from Python
      - object: bunny
      - step
      - keyframe: flatten
```

Run it with `python talk.py`. The folder of the script is the project folder, and the [command line options](../../options) are the same as for a C++ deck, for example `python talk.py --export`. The [examples](https://github.com/baptiste-genest/SlopeExamples) `arap_python` and `ripple_python` are two C++ talks rewritten in Python.

Text, formulas, images, plots and placement stay in the deck.

## Editing the script while it runs

Save the script and its animations are reloaded! You can also edit it in the [in-app editor](../../live/editor).

To avoid repeating slow computations at each reload, save their results in the cache:

```python
def geodesics(V, F, source):
    ...  # slow

dist = slope.cached("geodesics", geodesics, V, F, 0)
```

## Animation

Updaters work as in [C++](../../Primitives/Animation), with the same [parameters](../../live/params), keyframes and [snippets](../../live/snippets).

Python is much slower than C++ and an updater runs at each frame, so avoid Python loops over the vertices and use numpy operations instead.

```python
amp = slope.Params.Add("bunny/amplitude", 0.2, 0., 0.5)
wave = slope.Snippet.fn("wave")

def ripple(t):
    h = float(amp) * wave.map(V[:, 1])    # wave(y) at each vertex
    if t.afterKeyframe("flatten"):
        h *= 0.5
    bunny.updateMesh(V * (1 + h[:, None]))

bunny.updater = ripple
```

```lua title="snippets.lua"
--- wave
return function(y)
    return math.sin(8 * y - 3 * t.from_begin)
end
```

`wave.map(array)` calls the snippet function on each row of an (N,) or (N, 3) array and returns the N results. The loop runs in C++, so it is much faster than calling `wave(y)` in a Python loop.

## Polyscope

`.pc` is the polyscope object of a primitive, as in the [polyscope Python package](https://polyscope.run/py/). Add quantities to it with the usual polyscope calls, then use `slope.AddPolyscopeQuantity` to place a quantity in the deck:

```python
q = bunny.pc.add_vertex_scalar_quantity("height", V[:, 1])
height = slope.AddPolyscopeQuantity(q)
deck.registerObject("height", height)

def pulse(t):
    height.update(V[:, 1] * np.sin(t.inner_time))   # in place, same shape

bunny.updater = pulse
```

`update` takes the values, vectors, colors or UV coordinates of the quantity.

!!! warning "Import slope before polyscope"
    Otherwise you get an `ImportError`.

## What is available

Names and arguments are the same as in C++.
Geometry is given as numpy arrays or lists.


| Class | Use |
| --- | --- |
| `DeckLoader` | `init`, `registerObject`, `registerPlacer`, `run` |
| `Mesh`, `PointCloud`, `Point`, `Curve3D`, `CurveNetwork` | geometry, `.pc` for polyscope |
| `VectorField`, `VolumeGrid`, `MeshScalarField` | fields |
| `Shader` | [shaders](../../Primitives/Shader/basics), uniforms bound to Python functions, numpy textures |
| `Params`, `Snippet`, `Color` | [live values](../../live/params), `Snippet.fn(name).map(array)` |
| `AddPolyscopeQuantity` | a polyscope quantity as a deck object, `update(values)` |
| `PrimitiveGroup` | several primitives under one name, `group << a << b` |


!!! warning
    `--export_web` works for C++ decks only.
