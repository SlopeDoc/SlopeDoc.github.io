---
title: Board
---

When talking about math, it's hard to dodge function plots, when talking about results it's hard to dodge curves, so write them on a board!

<video src="../../../static/board.mp4" muted autoplay loop controls width="100%" >
</video>

```c++
show << Board::Add("fig", vec2(-M_PI, M_PI), vec2(-1.2, 1.2))->at("figure")
     << inNextFrame
     << Plot::Add("sine", "fig", [](scalar x){ return std::sin(x); })
     << Legend::Add("fig");
```

| Primitive | |
| --- | --- |
| `Board` | the frame: background, data rectangle, grid, axes, tick labels. No data of its own |
| [`Plot`](../plot) | one curve, drawn in the rectangle of the board it names |
| [`Scatter`](../scatter) | data points, drawn as marks |
| `Legend` | the names of the curves of a board, in one of its corners |

Each of these is a separate primitive, so you can make them appear and disappear when you want. To change the look of a board or a curve, edit its shader.

## Adding one

!!! note "```c++ Board::Add(std::string name, optional<vec2> x, optional<vec2> y, int w = 1100, int h = 620);```"
    If you give a range here, it is fixed. If you leave it out, it is a tunable parameter.
    `w` and `h` are the resolution of the frame, in pixels.

Other primitives refer to a board by its name. In `Plot::Add("sine", "fig", f)`, the second
argument is the board or its name. Use `setRange(x, y)` to change the view.

## Settings

All the settings of a board start with its name:

| Setting | | Default |
| --- | --- | --- |
| `fig/xrange` `fig/yrange` | the data interval across and up | (-1, 1) |
| `fig/xscale` `fig/yscale` | `linear` or `log` | linear |
| `fig/xstep` `fig/ystep` | distance between ticks in data units, 0 to choose round numbers automatically | 0 |
| `fig/tick_font` | `latex` or `text` | latex |
| `fig/tick_size` | how big the tick labels are | 0.4 |
| `fig/xticks` | where the labels are: `bottom` `top` `none` | bottom |
| `fig/yticks` | `left` `right` `none` | left |
| `fig/show_grid` `fig/show_axes` `fig/show_frame` | the grid, the lines x = 0 and y = 0, the border | true |
| `fig/background` `fig/grid` `fig/axis` | the rectangle, the grid lines, the axes and labels | white |
| `fig/line_width` | pixels, the frame and axis weight | 1.8 |

With latex ticks, each label has to be compiled. If the range changes every frame, use
`tick_font: text`.

## Axis names and labels

There are no automatic axis names. Add them yourself, as normal text.
Use `label(primitive, at)` to attach a text to a point given in data coordinates.

!!! note "```c++ Board::label(ScreenPrimitivePtr p, vec2 at, vec2 offset = vec2::Zero());```"
    `at` is in data units, on a log axis too. `offset` then shifts the
    label in screen units, so that it does not hide the point.

```c++
show << fig->label(Formula::Add("\\varepsilon_{20}"), vec2(20, 1e-4), vec2(-0.03, 0));
```

The label follows the point when the view changes, for instance with `setRange` or with a
snippet that controls `fig/xrange`.

In a deck, use `follow:` to place an item on a point of the board:

```yaml
- formula: \varepsilon_{20}
  follow: conv.last     # a snippet section returning a point of the board
  offset: [-0.05, 0]
```









## Setting a value

You can set each setting of a board, a curve or a legend in three ways. The first one in
this table has priority:

| | |
| --- | --- |
| a [snippet](../../../live/snippets) with that name | the snippet controls the value |
| a deck key, or `settings.set` from C++ | the value is fixed, and not in the Tuner |
| neither | the value is a [parameter](../../../live/params), which you change in the Tuner and which is saved |

```lua
--- fig/xrange
-- the view, and its motion, owned by the snippet
return vec2(-3.15 + 3.75 * t:sinceKeyframe("zoom"), 3.15)
```

```c++
fig->settings.set("xticks", "right");   // fixed, gone from the Tuner
```

## The legend

`Legend::Add("fig")` lists the curves and scatters of that board, in the order you
declared them. Each one has a sample of its line or mark (its swatch), and its `caption`, or its name
if it has no caption. The settings start with `fig_legend/`:

| Setting | | Default |
| --- | --- | --- |
| `fig_legend/corner` | `top_left` `top_right` `bottom_left` `bottom_right` | top_right |
| `fig_legend/text_size` | how big the captions are | 0.4 |
| `fig_legend/swatch` | length of a swatch, in pixels | 46 |
| `fig_legend/padding` | the space around and between | 12 |
| `fig_legend/background` `fig_legend/border` `fig_legend/text` | the box, its edge, the captions | |

## The shader is a file you edit

Boards and curves *are* [shaders](../../Shader/basics). The first time one is shown,
slope writes its shader to `views/<name>.glsl`. This file is hot-reloaded. Edit it while
the talk runs and the figure changes when you save. Delete it to go back to the default.

The uniforms are already set, with names close to the settings above. A board has
`background`, `grid_color`, `axis_color`, `grid_step`, `axis_at` (where x = 0 and
y = 0 fall), `line_width` and `show` (grid, axes, frame), and `iWorld()`
gives the position in data coordinates. For the uniforms of a curve and an example, see the
[curves](../plot#its-shader) page.

## Deck format

```yaml
- board: fig            # the frame
  at: figure            # placement, defaults to the board's name
  resolution: [1100, 620]
  yrange: [-1.35, 1.35] # xrange left out: a parameter, or owned by a snippet
  tick_font: text       # any setting of the table above

- legend: fig           # the legend of the board "fig"
  corner: bottom_left
```

Set the board of a [plot](../plot#deck-format) or a [scatter](../scatter#deck-format)
with `board:`. By default, it is the last board declared above it.
