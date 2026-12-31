---
title: Tunable parameters
---

<video src="../../static/live_tuner.mp4" muted autoplay loop controls playsinline width="100%"></video>

## Tunable parameters

A parameter is a number declared next to the code that reads it, tuned live in a panel, and saved for the next run. Parameters hold the constants a talk animates on, [snippets](snippets.md) the logic that turns them into motion, and both live in one namespace.

Declare a parameter next to the code that uses it:

```c++
auto amp   = Params::Add("amplitude", 0.2, 0., 1.);  // slider in [0,1]
auto speed = Params::Add("speed", 1.);               // unconstrained drag

spot->setUpdater([=](TimeObject t) {
    deform(spot, (scalar)amp, (scalar)speed * t.inner_time);
});
```

!!! note "```Params::Add(name, default, min, max)```, also ```AddInt```, ```AddBool```, ```AddColor```, ```AddVec2```, ```AddVec```, ```AddDir```"

If `min == max`, the value has no bounds. `AddAtLeast(name, default, min)` sets a minimum but no maximum.

A parameter can also be a choice in a list of names, for instance to switch between methods live. It is shown as a dropdown:

```c++
auto side = Params::AddEnum("fig/yticks", {"left", "right", "none"}, "left");
if (side.is("none")) ...
```



The object returned by `Params::Add` always gives the current value, and reading it is fast enough for inner loops. Press ``A`` to open the **Tuner** panel. It shows the parameters read by the updaters of the current slide, and a checkbox shows all of them. A name like `"group/name"` puts the parameter in a group. The polyscope camera does not move while you edit a value.

Press ``Ctrl+S`` to save the edited values to `views/params.json`. Only parameters you have edited are saved, the others keep the default value from the code. The file is loaded at startup, and hot-reloaded if you edit it by hand.

You can also declare a parameter in a [snippet](snippets.md) with `param("name", def, min, max)`, or in the [`uniforms:`](../Primitives/Shader/basics.md#deck-format) of a shader.

## Handles

It is easier to point at a position than to type it, so geometric parameters have a handle as well as sliders:

| Type | Button | Widget |
| --- | --- | --- |
| `vec3` | `3D` | a translation gizmo in the scene, the same one the `T` editor uses for transforms |
| `dir` | - | a ball oriented like the camera. Aim the unit vector with the mouse, right click to switch between the front and the back |
| `vec2` | `2D` | a crosshair dragged on the screen |

`all` and `none`, next to the panel's checkbox, turn the handles of all the listed parameters on or off. While a handle is on, the mouse does not act on the slide, so you cannot turn the camera by accident. Close the panel to get the mouse back.

A `vec2` parameter is in **screen coordinates**: `0..1` across the window, `y` up. This is the convention of `gl_FragCoord`, and the opposite of the one used by screen anchors. A shader can then draw an object exactly under its handle:

```glsl
#include <camera.glsl>
uniform vec2 center;

void main() {
    float d = length((screenPoint() - center) * iWindowSize);   // window pixels
    ...
}
```

`screenPoint()` is the position of the current pixel in the window, so this works wherever the shader is placed and whatever its `resolution:`. It does in 2D what `polyscopeRay` does for [3D scenes](../Primitives/Shader/scene.md).

## Overriding value



| | |
| --- | --- |
| `Params::setDefault(name, value)` | changes the default value. A saved or edited value is still used first |
| `Params::drive(name, value)` | forces the value. It replaces the one in the Tuner, and is never saved |
| `Params::valueOf(name)` | reads the value |



## Writing one from code

Your code usually reads parameters, but it can also write them:

```c++
Params::write("cursor", p);   // by name
amp.set(0.4);                 // or through the handle
```

## Use in a live demo

You can also show a parameter on your slides, for a live demo. By default, a parameter is only visible in the Tuner panel, but you can change that:



```c++
Params::setVisible("speed",  Params::Visible::None);    // nothing, unless the Tuner is open
Params::setVisible("energy", Params::Visible::Panel);   // its widget, in a small window
Params::setVisible("grab",   Params::Visible::Handle);  // its manipulator, in the scene
Params::setVisible("center", Params::Visible::Both);    // the widget and the manipulator
```

`None` is the default. The manipulator is the [handle](#handles) of the parameter, a gizmo for a `vec3` and a crosshair for a `vec2`.

In a deck, the four values are `none`, `panel`, `handle` and `both`:

```yaml title="deck.yaml"
- shader: field.frag
  uniforms:
    grab: {type: vec3, visible: handle}
```

