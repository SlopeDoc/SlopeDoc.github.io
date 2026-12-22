---
title: C++ objects
---

## Registering C++ objects

Anything the deck cannot express (computed geometry, quantities, a simulation step) is defined in C++ and registered under a name, then placed by the deck with `object: name`.

Use C++ objects for the computation, not for the animation details. For a value you only want to tune, use a [parameter](../../live/params). For the shape of a motion, use a [snippet](../../live/snippets).

```c++
    auto spot = Mesh::Add("spot.obj");
    spot->setUpdater([](TimeObject t){ /* ... */ }); // configure animation
    deck.registerObject("wobbly_spot",spot);
```

`registerObject` accepts several forms:

!!! note "```registerObject(name, std::function<PrimitiveInSlide()>)```: factory, primitive + state"
!!! note "```registerObject(name, std::function<PrimitivePtr()>)```: factory, default state"
!!! note "```registerObject(name, PrimitivePtr)``` / ```registerObject(name, PrimitiveInSlide)```: already-built"
!!! note "```registerObject(name, PrimitiveGroup)``` (or its factory): several primitives placed together"

A factory is a function that creates the primitive. It is called only once, the first time the deck uses the name. A hot reload then uses the same primitive again, so meshes, textures and compiled latex are not rebuilt.

### Keeping the tunable part out of C++

Even a heavy updater reads a few *numbers*, and you should not have to recompile to change them. Declare a [parameter](../../live/params) next to the updater that reads it, and tune it live:

```c++
deck.registerObject("wobbly_spot", []() {
    auto amp = Params::Add("spot/amplitude", 0.2, 0., 0.5);
    auto spot = Mesh::Add("spot.obj");
    spot->setUpdater([=](TimeObject t){
        deform(spot, (scalar)amp, t.inner_time);
    });
    return spot;
});
```

If you keep editing the *shape* of the motion rather than a constant, read it from a [snippet](../../live/snippets), so you no longer need to change the C++:

```c++
spot->setUpdater([=](TimeObject t){
    deform(spot, Snippet::get("amp"), Snippet::get("phase"));
});
```

The mesh and the deform loop stay in compiled C++. The amplitude and the phase are in a file that is reloaded when you save it.

### A registered shader keeps its deck inputs

You may need C++ to create a shader, for an updater, several passes or a data texture. You can still set its [`uniforms:`, `textures:` and `view:`](../../Primitives/Shader/basics#on-a-shader-registered-from-c) in the deck, on the `object:` item, as you would on a `shader:` item.

```yaml
- object: field
  view: {half: 2}
  uniforms:
    - reveal          # a snippet variable, fed with no C++ in the path
```

### Synchronizing with the deck : keyframes

An updater that tests `t.relative_frame_number` breaks when you reorder the steps of the deck. Instead, mark the frame in the deck with a [keyframe](../deck_format#keyframes) and test it by name. The test still works when you move the keyframe:

```yaml
- object: wobbly_spot
- step
- keyframe: noise_on
```

```c++
spot->setUpdater([=](TimeObject t){
    if (t.afterKeyframe("noise_on"))
        addNoise(spot, t.inner_time);
});
```

`afterKeyframe` is true from the marked frame on, `atKeyframe` exactly on it, `beforeKeyframe` strictly before. For an unknown label, they return false and print one warning in the terminal.

An updater can also read the time since a keyframe, or a weight between 0 and 1, to make smooth changes instead of sudden ones, see [animation](../../Primitives/Animation#counting-from-a-keyframe).
