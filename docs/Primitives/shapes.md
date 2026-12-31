---
title: Shapes & arrows
---

To show how things are connected, link them with arrows and put them in boxes!

<video src="../../static/box_arrows.mp4" muted autoplay loop controls width="100%" >
</video>

```yaml title="deck.yaml"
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

## Arrows

An arrow connects two things. Its endpoints are updated **every frame**, so the arrow follows its targets when they move or when you drag them.

```yaml title="deck.yaml"
- arrow:
    from: KR2               # an item id, a label, [x, y] on screen or [x, y, z] in the scene
    to: {follow: query_point}   # anything follow: accepts
    bend: 0.25              # curvature, as a fraction of its length, 0 being straight
    head: 0.015             # arrowhead size
    margin: 0.01            # gap kept between an endpoint and its target
    color: "#aa0000"
    from_offset: [0, 0.02]  # shift the attach points, also to_offset
```

If an endpoint is an item, the arrow stops just before its border, at a distance set by `margin`.

## Boxes

A `box:` has no position of its own. It contains items, draws a rectangle around
them, and follows them as they move or when they are hot-reloaded:

```yaml title="deck.yaml"
- box:
    - latex: framed content
    - image: fig.png
  padding: 0.02         # margin around the contents, also padx / pady
  pad_top: 0.06         # one side only, also pad_bot / pad_left / pad_right
  color: "#333333"      # the outline
  thickness: 2
  filled: true          # with the background color, also fill_color, alpha
  id: my_box            # so operations can refer to the box itself
```

## In C++

You can also draw any vector shape. It stays sharp at any size, can be animated, and is drawn from one end to the other when it appears:

```c++ title="main.cpp"
auto circle = Shape2D::Circle(vec2(0.5, 0.5), 0.1);
circle->style.color = Color(0.8, 0.1, 0.1);
deck.registerObject("circle", circle);
```

The coordinates of a shape go from 0 to 1, relative to the screen size. The shape is then centered on the position you place it at. You can place, drag and animate it like any other screen primitive.

Every shape has a ```ShapeStyle```: `color`, `fill_color`, `thickness` (pixels at 1080p, scaled with the window) and `filled`.

??? note "Builders of `Shape2D`"
    ```c++
    Shape2D::Line(a, b)
    Shape2D::Bezier(a, control, b)
    Shape2D::Circle(center, radius)
    Shape2D::Rect(center, size)
    Shape2D::Add(std::vector<vec2> points, bool closed) // any polyline
    ```

For ```Arrow2D``` and ```Box2D```, see [pure C++](../../workflow/primitives#arrows-and-boxes).
