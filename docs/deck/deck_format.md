---
title: Deck format
---

## Deck format

A deck is a list of frames, each frame a list of *items*:

```yaml
slides:
  - frame:
      - title: First slide
      - ...
  - frame:
      - ...
    same_title: true      # keep the previous frame's title
```

### Content items

The keys of each primitive are listed on its own page, in a **Deck format** section.

This page covers the keys that work for all of them, for placement, steps, keyframes,
ids and groups, and operations.

### Placement

A screen item takes one placement key:

```yaml
- latex: a label to drag
  id: my_text             # a name, to refer to this item
  at: my_label            # persistent, drag-editable label
- formula: x^2
  at: [0.5, 0.4]          # fixed position
- latex: some text
  at: TOP                 # TOP | CENTER | BOTTOM
- image: logo.png
  at: BOTTOM_RIGHT        # flush to an edge or a corner
  offset: [0, -0.05]      # shifts any placed item, so items can share a label
- image: fig.png
  below: my_text          # below/above/right_of/left_of another item
  padding: 0.05
- formula: p
  follow: fx.center       # follows a moving point instead of a fixed position
  offset: [0.025, -0.03]
```

`TOP_LEFT`, `TOP_RIGHT`, `BOTTOM_LEFT`, `BOTTOM_RIGHT`, `LEFT` and `RIGHT` put
the item against that edge or corner of the window, at a distance set by `config: margin`.
The distance is measured from the border of the item, so items of different sizes line up.

If you give no placement, an `image` item gets a label made from its filename, so you can always drag it.

`follow:` attaches an item to a moving point of the 3D scene, of the screen, or of a shader's world space, see [tracking](../../placement/tracking#deck-format).

### State

Any screen item also takes the fields below. They change how the item looks
on this slide, not the primitive itself:

```yaml
- image: fig.png
  at: fig
  alpha: 0.5              # opacity
  rot: 20                 # rotation, in degrees
  zoom: 1.5               # scales this placement
  depth: 1                # drawn above lower depths, 0 by default
```

??? note "`zoom` and `scale` are different things"
    `scale` (on `image`, `gif`, `video`, `latex`) is the default size
    of the primitive. `zoom` changes its size on one slide, and the change is animated.

### Steps

A `- step` line splits a frame into clicks, like `inNextFrame` in C++. Every item after it appears on the next click.

```yaml
- frame:
    - latex: What is a bunny?
      id: question
      at: question
    - step
    - latex: A mesh with ears.
      below: question
```

### Keyframes

A `keyframe:` labels the frame it appears in, so C++ [updaters](../../Primitives/Animation) can test `t.afterKeyframe("label")` (also `atKeyframe`, `beforeKeyframe`) instead of counting frames. The test still works when you move the label in the deck.

```yaml
- image: usual_pipeline.png
- step
- keyframe: pipeline_shown
- image: reconstruction.png
```

### A template on every frame

`template:`, beside `slides:`, lists items added to every frame, behind the frame's own items. Use `no_template` to leave them out of a frame.

```yaml
template:
  - latex: \color{gray} My talk
    at: footer
slides:
  - frame:
      - title: First slide
  - frame:
      - title: A frame without the footer
    no_template: true
```

All frames share the same primitives, so a footer stays still during a slide change instead of fading out and in. A template cannot contain a `- step`.

### Bonus slides

Write `- bonus` between two frames to keep extra slides for the questions. The slides after it are not counted in the slide number.

```yaml
slides:
  - frame:
      - title: Thank you!
  - bonus
  - frame:
      - title: More results
```

### Named groups

Any other top-level key defines a group of items. Write its name in a frame to insert its items there. A group is a list of items, or has `params:` and `items:` if it takes arguments:

```yaml
axes:
  params: {label: x}      # an empty default must be given at each call
  items:
    - object: grid
    - latex: $label
      at: x_label
slides:
  - frame:
      - axes              # the defaults
      - object: curve
  - frame:
      - axes: time_axes   # a call, its arguments beside it
        label: t
      - object: other_curve
```

`$name` is replaced by the argument, which can be a number, a list or a text. Inside a longer text, write `${name}`. `${id}` is the id of the call. A group can contain `- step`.

### Background

`background:` sets the [background color](../../Primitives/colors#background) from that frame on:

```yaml
- background: bg              # a named color
- background: [0.05, 0.05, 0.08]
```

### Referencing items : ids and groups

Operations refer to an item by its key (image filename without extension, object name, `title`), or by its `id:` if it has one. An `id:` names a primitive, like a variable in C++. Without an `id:`, two items written the same way are two different primitives. You can also put any item in a group with `group: name`. A group has no position of its own, and an operation on a group applies to each of its items.

```yaml
- formula: \mathcal{S}
  id: isurf
- latex: a remark
  group: side_notes
```

### Operations

After a `- step` (or in a later frame), you can change existing items:

```yaml
- step
- remove: [old_fig, side_notes]   # item ids or groups, or a group call's id
- isurf                           # shows it again, where it was last placed
- replace: fig
  with: {image: better_fig.png}
- set: isurf                      # re-place an existing item,
  at: new_label                   # transition animated
- set: fig                        # or restyle it without moving it,
  alpha: 0.3                      # any of the state fields above
  rot: -20
```

!!! warning "Typos"
    Unknown keys are reported in the terminal. If an item does not move where you expect, check the indentation. A field must be aligned with the first key after its item's dash.
