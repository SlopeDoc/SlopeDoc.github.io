---
title: Python decks
---

Many people, in geometry and elsewhere, use Python, so here it is! 

The yaml format does not change at all and you can register the objects of a deck from a Python script instead of C++.
This also has the ***huge*** advantage of not having to recompile anything, and the animations themselves are also hot-reloaded!

The good thing with Python is that it's super easy to use, just do:

```
pip install slope-slides
```

The module is imported as `slope`. LaTeX, ImageMagick and ffmpeg are needed as for a C++ project, see [dependencies](../../cmake#dependencies).

### A minimal Python deck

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

### Editing the script while it runs

In Python even the animations are hot-reloaded! You can even edit the script in the [in-app editor](../../live/editor).

To avoid recomputing heavy stuff at each reload, save your results in the cache:

```python
def geodesics(V, F, source):
    ...  # slow

dist = slope.cached("geodesics", geodesics, V, F, 0)
```

### Animation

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

### Polyscope

`.pc` is the polyscope object of a primitive, the one of the [polyscope Python package](https://polyscope.run/py/). Its quantities are added with the usual polyscope calls, and `slope.AddPolyscopeQuantity` makes one an object of the deck:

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
    `import polyscope` then uses the polyscope inside slope. The other order raises an `ImportError`.

### What is available

The API/names and arguments are the same as in C++.
Geometry is given as numpy arrays or lists for performance.


| Class | |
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
