---
title: C++/Python objects
---

Anything the deck cannot express (computed geometry, quantities, a simulation step) is defined in C++/Python and registered under a name, then placed by the deck with `object: name`.

Use these objects for the computation, not for the animation details. For a value you only want to tune, use a [parameter](../../live/params). For the shape of a motion, use a [snippet](../../live/snippets).

=== "C++"

    ```c++ title="main.cpp"
    auto spot = Mesh::Add("spot.obj");
    spot->updater = [](TimeObject t){ /* ... */ }; // configure animation
    deck.registerObject("wobbly_spot",spot);
    ```

=== "Python"

    ```python title="talk.py"
    spot = slope.Mesh.Add("spot.obj")

    def animate(t):
        ...  # configure animation

    spot.updater = animate
    deck.registerObject("wobbly_spot", spot)
    ```

??? note "Forms of `registerObject`"
    ```c++
    registerObject(name, std::function<PrimitiveInSlide()>) // factory, primitive + state
    registerObject(name, std::function<PrimitivePtr()>) // factory, default state
    registerObject(name, PrimitivePtr) // already built
    registerObject(name, PrimitiveInSlide) // already built
    registerObject(name, PrimitiveGroup) // (or its factory) several primitives placed together
    ```

    A factory is a function that creates the primitive. It is called only once, the first time the deck uses the name. A hot reload then uses the same primitive again, so meshes, textures and compiled latex are not rebuilt.

    In Python, there is no factory. Give `registerObject` a primitive, `primitive.at("label")` or a `PrimitiveGroup`.

## Keeping the tunable part in snippets

If you keep editing the *shape* of the motion, read it from a [snippet](../../live/snippets), so you no longer need to change the C++/Python code.

## A registered shader keeps its deck inputs

You may need C++/Python to create a shader, for an updater, several passes or a data texture. You can still set its [`uniforms:`, `textures:` and `view:`](../../Primitives/Shader/basics#on-a-shader-registered-from-cpython) in the deck, on the `object:` item, as you would on a `shader:` item.

```yaml title="deck.yaml"
- object: field
  view: {half: 2}
  uniforms:
    - reveal          # a snippet variable, read with no C++/Python code
```

## Synchronizing with the deck : keyframes

To start a C++/Python animation on a given slide, mark this slide in the deck with a [keyframe](../deck_format#keyframes) and test it by name, not by slide number. It still works when you add or move slides:

```yaml title="deck.yaml"
- object: wobbly_spot
- step
- keyframe: noise_on
```

`afterKeyframe` is true from the marked frame on, `atKeyframe` exactly on it, `beforeKeyframe` strictly before.

For smooth changes instead of sudden ones, see [animation](../../Primitives/Animation#counting-from-a-keyframe).
