---
title: Shapes & arrows
---

## 2D vector graphics

Live vector shapes, drawn every frame: resolution independent, animatable, with a *draw-on* intro (the stroke grows along its arc length).

```c++
auto circle = Shape2D::Circle(vec2(0.5, 0.5), 0.1);
circle->style.color = RGBA(0.8f, 0.1f, 0.1f, 1.f);
show << circle->at("circle_label");
```

### Builders

!!! note "```Shape2D::Line(a, b)``` / ```Bezier(a, control, b)``` / ```Circle(center, radius)``` / ```Rect(center, size)```"
!!! note "```Shape2D::Add(std::vector<vec2> points, bool closed)```: any polyline"

Give the coordinates of a shape in $[0,1]^2$, relative to the screen size. The shape is then centered on the position you place it at. You can place, drag and animate it like any other screen primitive.

Every shape has a ```ShapeStyle```: `color`, `fill_color`, `thickness` (pixels at 1080p, scaled with the window) and `filled`.

### Arrows

```Arrow2D``` connects two things. Its endpoints are updated **every frame**, so the arrow follows its targets when they move or when you drag them.

```c++
show << Arrow2D::Add(Arrow2D::Attach(formula),        // a screen primitive
                     Arrow2D::AttachLabel("target")); // a persistent label
```

An endpoint is a fixed position, a label, or a screen primitive. For a screen primitive, the arrow stops at the border of its bounding box, with a small `margin`. Each endpoint also has an `offset`, to adjust where the arrow starts and ends.

| Field | Effect |
| --- | --- |
| `bend` | how much the arrow curves, as a fraction of its length |
| `head` | arrowhead size, relative units |
| `margin` | gap kept between an endpoint and its target |
| `from.offset` / `to.offset` | shift of the attach points |

### Enclosing boxes

```Box2D``` draws a rectangle around other screen primitives, with some `padding`. It is updated every frame, so the box still fits when you drag its contents or when they are hot-reloaded.

```c++
auto box = Box2D::Add(theorem, formula);
box->style.filled = true;   // filled with the background color by default,
                            // or box->setFillColor(...)
show << box;
```

Like any primitive, the box is drawn in the order you add it to the slide. Add it *before* its targets to draw it behind them, *after* to cover them.

In a deck, arrows and boxes are the `arrow:` and `box:` items, [below](#deck-format).

## Example:

<video src="../../static/box_arrows.mp4" muted autoplay loop controls width="100%" >
</video>

```yaml
  - frame:
      - title: The big Theorem
        at: TOP
      - step
      - box:
          - latex: \textbf{Theorem.}
            at: th1
            id: th1
          - step
          - formula: \sum_{n\geq 1} \frac1{n^2} = \frac{\pi^2}{6}
            below: th1
        id: thbox
        padx: 0.1
        pady: 0.02
        filled: true
      - step
      - set: th1
        at: th1_2
      - latex: nice!
        id: targ
      - arrow:
          from: thbox
          to: targ
```



## Deck format

```yaml
- arrow:
    from: KR2               # an item id, a label, [x, y] on screen or [x, y, z] in the scene
    to: {follow: query_point}   # anything follow: accepts
    bend: 0.25              # curvature, 0 being straight
    color: "#aa0000"
    from_offset: [0, 0.02]  # shift the attach points
```

The endpoints follow their targets, so an arrow between two items stays attached
when they move.

A `box:` has no position of its own. It contains items, draws a rectangle around
them, and follows them as they move:

```yaml
- box:
    - latex: framed content
    - image: fig.png
  padding: 0.02         # margin around the contents, also padx / pady
  pad_top: 0.06         # one side only, also pad_bot / pad_left / pad_right
  color: "#333333"      # the outline
  thickness: 2
  filled: true          # also fill_color, alpha
  id: my_box            # so operations can refer to the box itself
```
