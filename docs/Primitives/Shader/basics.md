---
title: Basics
---

<video src="../../../static/shader1.mp4" muted autoplay loop width="100%" >
</video>

You need to express something that would require control over literally every pixel of the screen? Do it with a shader!

Slope has ShaderToy-style shaders and basic GPU computing, all hot-reloaded!

```yaml title="deck.yaml"
- shader: plasma.frag
  at: screen
```

```glsl title="plasma.frag"
void main() {
    vec2 uv = gl_FragCoord.xy / iResolution;
    float v = sin(uv.x * 10.0 + iTime)
            + sin(uv.y * 10.0 + iTime * 1.3)
            + sin((uv.x + uv.y) * 10.0 + iTime * 0.7)
            + sin(length(uv - 0.5) * 20.0 - iTime * 2.0);
    fragColor = vec4(0.5 + 0.5 * sin(v * 1.5707 + vec3(0.0, 2.0, 4.0)), 1.0);
}
```

## Writing the shader itself

If your `.frag` file has no `#version` line, slope adds the declarations below at the top. If you write your own `#version`, slope adds nothing, not even the uniforms.

| Uniform | Type | Meaning |
| --- | --- | --- |
| `iResolution` | vec2 | render target size, pixels |
| `iAspect` | float | `iResolution.x / iResolution.y` |
| `iTime` | float | seconds since the primitive appeared |
| `iTimeDelta` | float | seconds since last frame |
| `iFrame` | int | frames this shader has rendered |
| `iFrameRate` | float | frames per second, smoothed |
| `iMouse` | vec4 | xy = cursor (px, y up), zw = last click, z<0 while unpressed |
| `iMouseNorm` | vec2 | cursor in 0..1 across the rect, y up |
| `iHovered` | float | 1.0 while the cursor is over the rect |
| `iDate` | vec4 | year, month(1-12), day, seconds since midnight |
| `fragColor` | out vec4 | the color of the pixel, write your result here |

## Following the talk

Like all primitives, shaders have updaters that receive a TimeObject! Even better, its content is also given to the shader as uniforms, so your shaders can follow your talk smoothly!

| Uniform | Meaning |
| --- | --- |
| `from_begin` | seconds since the slideshow started |
| `from_action` | seconds since the last slide change |
| `inner_time` | = `iTime` |
| `delta_time` | = `iTimeDelta` |
| `absolute_frame_number` | current slide index in the deck |
| `relative_frame_number` | slides since this shader appeared |
| `transition_parameter` | 0 → 1 across the intro/outro |
| `slide_progress` | 0 → 1 across the whole slide change, the same for every primitive |

To make a smooth change at a [keyframe](../../Animation#keyframes), use the same functions as in an updater, without the `t.`:

```glsl
vec3 color = mix(vec3(0.5), vec3(1, 0, 0), sinceKeyframe("result"));
```

For anything longer, compute a value in a [snippet](../../../live/snippets) and read it as a uniform, see [below](#reading-a-value-that-already-exists).

## Declaring your own uniforms

In a deck, a `shader:` item sets the inputs of the shader, which are its
uniforms, its textures, and the region of the plane it draws:

```yaml title="deck.yaml"
- shader: sky.frag
  resolution: [900, 600]
  uniforms:
    sun:      dir                                       # a type name on its own
    steps:    {type: int, default: 64}                  # long form, with a default
    tint:     {type: color, default: "#ffcc88"}
    speed:    {type: float, default: 1.0, min: 0, max: 5}   # bounded, so a slider
    controls: "vec3[8]"                                 # an array
  textures:
    noise: noise.png
    grad:  {file: gradient.png, filter: nearest, wrap: repeat}
```

Each uniform **declared with a type** becomes a persistent [tunable parameter](../../../live/params). An entry
with no type reads an existing value instead, see below.

Types are `float`, `int`, `bool`, `vec2`, `vec3`, `dir` and `color` (vec4). A `dir` is a
unit vector. Bounds are
optional. A parameter with bounds is shown as a slider, otherwise as a field you drag.

`<type>[N]` declares an array, from 1 to 64 elements. The shader sees
`uniform vec3 controls[8];` and the panel shows one parameter per element, named
`controls[0]` to `controls[7]`, each with its own handle. Its `default` is a list of one
value per element. Don't forget the quotes. Without them, yaml reads the brackets as a list,
so write `{type: "vec3[8]", default: [...]}`.

??? tip "Unknown names never throw"
    If the shader does not declare a uniform that you set, nothing happens and there is no error. So you can add and remove uniforms freely while you edit the shader live.

### Reading a value that already exists

An entry with **no type** takes the value of the [snippet variable](../../../live/snippets) or
[parameter](../../../live/params) with that name. This is the simplest way to send a value
computed elsewhere to a shader:

```yaml title="deck.yaml"
- shader: field.frag
  id: fx
  uniforms:
    - center                   # a snippet variable, or a parameter, already declared
    - radius
    speed: {type: float, default: 1.0, max: 5}   # the typed form still applies
```

## Textures

Each entry of `textures:` loads an image file. Declare a sampler with the same name in the
shader to read it:

```glsl
uniform sampler2D noise;
uniform vec2      noise_size;   // optional, its size in pixels
```

`filter` is `linear` (default) or `nearest`, `wrap` is `clamp` (default) or `repeat`.

A texture can also come from a lua function instead of an image file, see [snippet functions in
shaders](../../../live/snippets#snippet-functions-in-shaders).

## `view` : the shader's world space

`view:` sets which region of the plane the shader draws. Slope then knows which point each
pixel shows, so you can for instance place a label on a point of the shader:

```yaml title="deck.yaml"
- shader: field.frag
  view: {half: 4}                       # half the height it shows, in world units
- shader: other.frag
  view: {center: [1, 0], half: zoom}    # a fixed center, and a half-height read live
```

`view: 4` on its own is `{half: 4}`, centered on the origin. `half` and `center` can also be
the name of a snippet variable or a parameter, so you can animate the view.

You can also give one interval per axis, when x and y are different quantities, as in a plot
or a spectrogram. The two axes then have independent scales.

```yaml title="deck.yaml"
- shader: convergence.frag
  view: {x: [0, 20], y: [-5, 0.5]}
```

In both cases, `iWorld()` is the world position of the current pixel. `iPixelXY()` is the size
of one pixel in world units, for each axis, and `iPixel()` is the vertical one only. Use
`iPixelXY()` to compute line widths, so that lines have the same thickness whatever the scale
of the axes.

To place a label on a point *of that space*, use `follow:`, see the
[tracking page](../../../placement/tracking#following-a-point-of-a-shader). This needs a
`view:`.

## Sharing code with `#include`

```glsl
#include "sdf.glsl"       // next to the including file, else the project data path
#include <colormap.glsl>  // the shader stdlib
```

The text of the file is copied in place of the `#include` line, before the shader is compiled. You can use `#pragma once`. Files that include each other in a loop give an error.

## In C++/Python

The deck is enough for most shaders with a single pass. For several passes, feedback from the previous frame
(ping-pong) or storage buffers, create the shader in C++/Python, see [advanced usage](../advanced), then [register](../../../deck/objects) it:

=== "C++"

    ```c++ title="main.cpp"
    auto fx = Shader::FromFile("field.frag");
    deck.registerObject("field", fx);
    ```

=== "Python"

    ```python title="talk.py"
    fx = slope.Shader.FromFile("field.frag")
    deck.registerObject("field", fx)
    ```

Declare `uniform float radius;` in the shader, then set a fixed value:

=== "C++"

    ```c++
    fx->set("radius", 0.3f);
    ```

=== "Python"

    ```python
    fx.set("radius", 0.3)
    ```

or bind it to a function, called every frame:

=== "C++"

    ```c++
    fx->bind("radius", [&]{ return slider_value; });
    ```

=== "Python"

    ```python
    fx.bind("radius", lambda: slider_value)
    ```

`set`/`bind` accept `float`, `int`, `vec2`, `vec` (vec3) and `RGBA` (vec4). In Python, give a number, or a list of 2 to 4 numbers.

You can also give `bind` **only a name**. The uniform then takes the value of the [parameter or snippet variable](../../../live/snippets) with that name:

=== "C++"

    ```c++
    fx->bind("reveal");                          // uniform <- the value called "reveal"
    fx->bind({"show_field", "show_basin"});      // several at once
    ```

=== "Python"

    ```python
    fx.bind("reveal")                          # uniform <- the value called "reveal"
    fx.bind(["show_field", "show_basin"])      # several at once
    ```

This works for values with 1 to 4 components, from `float` to `vec4`. A name in a deck works in the same way.

To set the `view` with one interval per axis, use `setViewRect(lo, hi)`.

### On a shader registered from C++/Python

`uniforms:`, `textures:` and `view:` also work on an `object:` that is a shader created in C++/Python, for instance
because it needs an updater:

```yaml title="deck.yaml"
- object: field
  view: {half: 2}
  uniforms:
    - reveal
```

The parameters are named after the object, not after the `id:` of the item, so they are the
same on every slide that shows it. A hot reload only changes what the deck has set, and keeps what
you bound in C++/Python. Write these keys on one item only, otherwise you get a warning. They do
not work on an `object:` that is a group or is not a shader.
