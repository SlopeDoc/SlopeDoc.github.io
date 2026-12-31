---
title: Curves
---

A curve is its own primitive, drawn over the rectangle of its [board](../board):

```yaml title="deck.yaml"
- plot: sine            # "board: fig" implied, the last board declared
  snippet: sine         # one source: snippet, data, values, points
  color: "#2f7fd1"
  width: 4
  caption: $\sin x$
```

To plot a formula, write it as a snippet function and use `snippet:`. You can also plot your own data:

```yaml title="deck.yaml"
- plot: residuals
  data: residuals.csv                  # a csv file with two columns
- plot: measures
  points: [[0, 0], [1, 0.5], [2, 0.2]] # a list of [x, y]
- plot: energy
  values: [0.1, 0.4, 0.9]              # a list of y
  span: [0, 2]                         # the interval they cover, optional
```

C++ and [Lua](../../../live/snippets) functions are sampled over the x range of the
board, and can change over time. A csv file is reloaded when it is saved, so a figure can
update while your experiment runs.

## Settings

| Setting | Meaning | Default |
| --- | --- | --- |
| `sine/color` | color of the curve | next in the board's palette |
| `sine/width` | stroke width in pixels | 3 |
| `sine/reveal` | how much of it is drawn, 0 to 1 | 1 |

`caption` is the text shown in the [legend](../board#the-legend). By default, it is the
name of the curve.

## Its shader

The first time a curve is shown, slope writes its shader to `views/<name>.glsl`, a file you
can edit, see [the board page](../board#the-shader-is-a-file-you-edit). For example, you can make the curve dashed:

??? note "Shader of a dashed curve"
    The uniforms of a curve are `samples` (the values of the curve), `span` (the x interval they cover), `color`, `line_width` and `reveal`. `#include <plot.glsl>` gives you functions to draw curves in data coordinates, see the [shader stdlib](../../Shader/stdlib).

    ```glsl
    #include <plot.glsl>
    uniform sampler2D samples;
    uniform vec2  span;
    uniform vec4  color;
    uniform float line_width, reveal;

    void main() {
        vec2 px = iPixelXY(), p = iWorld();
        float d = sdGraph(p, dataAt(samples, span, p.x),
                             dataSlope(samples, span, p.x), px);
        float a = color.a * stroke(d, line_width)
                * dashMask(p, vec2(9.0, 6.0), px)      // mark, gap, in pixels
                * inSpan(p.x, span, px.x)
                * revealMask(p.x, span, reveal, px.x);
        fragColor = vec4(color.rgb, a);
    }
    ```

## In C++

```c++ title="main.cpp"
deck.registerObject("sine", Plot::Add("sine", "fig", [](scalar x){ return std::sin(x); }));
```

??? note "```c++ Plot::Add(name, board, ...)```"
    ```c++
    Plot::Add("f",   fig, [](scalar x){ return x*x; });   // a C++ callable
    Plot::Add("res", fig, "residuals.csv");               // two columns
    Plot::Add("pts", fig, points);                        // vector<vec2>
    Plot::Add("y",   fig, ys, vec2(0, 10));               // values on a grid
    Plot::FromSnippet("lua", fig, "profile");             // a Lua section
    ```
