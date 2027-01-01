---
title: Transforms
---

As for [2D positions](../../placement/placement), give a label to a 3D object to place it live:

```yaml title="deck.yaml"
- mesh: bunny.obj
  id: bunny
  at: bunny_left
- step
- set: bunny
  at: bunny_right           # moves from one transform to the other
```

Then press ```T``` to move the object with gizmos, and ```Ctrl+S``` to save its transform.

Here is the transition between two slides with different transforms:
<video src="../../static/guizmos.mp4" muted autoplay loop width="100%" >
</video>

## Animated transforms

To move an object during a slide, use `transform:`

```yaml title="deck.yaml"
- mesh: bunny.obj
  transform:
    pos: orbit              # a snippet variable
    scale: 2                # a number, or [x, y, z]
    axis: [0, 1, 0]         # rotation axis, z by default
    angle: 45               # in degrees
```

Each field can be a value or the name of a [parameter](../../live/params) or a [snippet](../../live/snippets) variable, read every frame. With `at: <label>`, `transform:` is added to the transform of the label, which you can still move with the gizmo.

## In C++/Python

To set the transform of an object in C++:

``` c++ title="main.cpp"
auto M = Mesh::Add("bunny.obj");
M->localTransform = Transform::ScalePositionRotate(...);
```

You can also register an object with its label, so that you don't have to write `at:` in the deck:

=== "C++"

    ``` c++ title="main.cpp"
    deck.registerObject("bunny", M->at("bunny"));
    ```

=== "Python"

    ```python title="talk.py"
    deck.registerObject("bunny", M.at("bunny"))
    ```

??? note "Builders of `Transform`"
    ```c++
    Transform Translation(const vec& x)
    Transform AxisAngle(scalar th, vec x)
    Transform Scale(const vec& x)
    Transform Scale(scalar s)
    Transform ScalePositionRotate(const vec& s, const vec& p, vec axis, scalar th)
    Transform ScalePositionRotate(const vec& s, const vec& p, const mat& R)
    ```
