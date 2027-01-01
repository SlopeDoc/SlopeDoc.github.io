---
title: Tunable parameters
---

<video src="../../static/live_tuner.mp4" muted autoplay loop playsinline width="100%"></video>

Where should this point be? Which method looks better? Which color? No need to guess and rebuild, tune it live!

=== "main.cpp"

    ```c++
    --8<-- "demos/live/tuner/main.cpp"
    ```

=== "talk.py"

    ```python
    --8<-- "demos/live/tuner/talk.py"
    ```

=== "snippets.lua"

    ```lua
    --8<-- "demos/live/tuner/snippets.lua"
    ```

=== "deck.yaml"

    ```yaml
    --8<-- "demos/live/tuner/deck.yaml"
    ```

Press ``A`` to open the **Tuner** panel. It shows the parameters used by the current slide, or all of them with the checkbox. Press ``Ctrl+S`` to save your changes to `views/params.json`, which is loaded at the next run. You can also edit this file by hand while the slides run.

A name like `"group/name"` puts the parameter in a group of the panel. You can read a parameter by its name in [snippets](snippets.md), [shaders](../Primitives/Shader/basics.md#declaring-your-own-uniforms) and the deck.

## Types

In Python, write `slope.Params.Add(...)`, with the same arguments.

| C++/Python | In the Tuner |
| --- | --- |
| `Params::Add(name, default, min, max)` | a slider, or a value to drag if there are no bounds |
| `Params::AddAtLeast(name, default, min)` | the same, with a minimum only |
| `Params::AddInt(name, default, min, max)` | the same, for an integer |
| `Params::AddBool(name, default)` | a checkbox |
| `Params::AddEnum(name, {choices...}, default)` | a list of names, read with `falloff.is("smooth")` (`falloff.is_("smooth")` in Python), or as an index in Lua |
| `Params::AddColor(name, default)` | a color picker |
| `Params::AddVec2(name, default)` | two values, and a [handle](#handles) on the screen |
| `Params::AddVec(name, default)` | three values, and a [handle](#handles) in the scene |
| `Params::AddDir(name, default)` | a ball to aim a unit vector with the mouse. Right click to switch between the front and the back |

In a deck, each uniform of a [shader](../Primitives/Shader/basics.md#declaring-your-own-uniforms) declared with a type is also a parameter:

```yaml title="deck.yaml"
- shader: field.frag
  uniforms:
    center: {type: vec3, default: [0, -0.7, 0.2]}
    tint:   {type: color, default: "#e07345"}
    radius: {type: float, default: 0.5, min: 0.1, max: 1.5}
```

## Handles

To avoid typing coordinates, you can drag points in 2D or 3D in the scene. Click `3D` next to a `vec3` to move it with a gizmo in the scene, as in the video, or `2D` next to a `vec2` to drag it on the screen. `all` and `none` turn every handle on or off.

A `vec2` is in **screen coordinates**, `0..1` across the window with `y` up. In a shader, `screenPoint()` gives the current pixel in the same coordinates, so you can draw an object under its handle:

```glsl
#include <camera.glsl>
uniform vec2 center;

void main() {
    float d = length((screenPoint() - center) * iWindowSize);   // window pixels
    ...
}
```

## Use in a live demo

You can also show a parameter on the slide, without the Tuner, to change it in front of the audience:

```yaml title="deck.yaml"
- shader: field.frag
  uniforms:
    center: {type: vec3, visible: handle}   # none, panel, handle or both
```

For a parameter declared in C++/Python:

=== "C++"

    ```c++ title="main.cpp"
    Params::setVisible("handle",  Params::Visible::Handle);  // only its handle
    Params::setVisible("falloff", Params::Visible::Panel);   // its list, in a small window
    // also Both, and None which is the default
    ```

=== "Python"

    ```python title="talk.py"
    slope.Params.setVisible("handle", slope.Params.Visible.Handle)   # only its handle
    slope.Params.setVisible("falloff", slope.Params.Visible.Panel)   # its list, in a small window
    # also Both, and None_ which is the default
    ```

## Custom widgets

For anything other than a value (e.g. a button), write your own ImGui widget in C++ and add it to a slide:

```c++ title="main.cpp"
deck.registerObject("restart", ImGuiWidgets::Add([]() {
    if (ImGui::Button("restart"))
        restart();
}, "simulation"));
```

```yaml title="deck.yaml"
- object: restart
```

??? note "```ImGuiWidgets::Add(const std::function<void()>& callback,std::string window_name)```"
    ```window_name``` is the title of the window of the widget.

## Changing a value from code

| Function | Effect |
| --- | --- |
| `radius.set(0.4)`, `Params::write("radius", 0.4)` | sets the value, within its bounds. It is never saved |
| `Params::drive(name, value)` | the same, with a json value |
| `Params::setDefault(name, value)` | changes the default value. A saved or edited value is still used first |
| `Params::valueOf(name)` | reads the value |

In Python, use `radius.set(0.4)` or `slope.Params.write("radius", 0.4)` to set a value, and `slope.Params.read("radius")` to read it.
