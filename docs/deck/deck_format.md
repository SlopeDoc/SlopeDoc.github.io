---
title: Deck format
---

A deck is a list of frames, each frame a list of *items*:

```yaml title="deck.yaml"
slides:
  - frame:
      - title: First slide
      - ...
  - frame:
      - ...
    same_title: true      # keep the previous frame's title
```

## Content items

The keys of each primitive are on its [own page](../../Primitives/screen_primitives).

This page covers the keys that work for all of them, for placement, steps, keyframes,
ids and groups, and operations.

## Placement

A screen item takes one placement key:

```yaml title="deck.yaml"
- latex: a label to drag
  at: my_label            # a label, or TOP, BOTTOM_RIGHT, [0.5, 0.4]
- image: fig.png
  below: my_text          # below/above/right_of/left_of another item
- formula: p
  follow: fx.center       # follows a moving point
- image: chart.png
  on: wall                # flat on a plane of the 3D scene
```

See [placement](../../placement/placement), [tracking](../../placement/tracking) and [world planes](../../placement/world_planes).

## State

You can also use the fields below on any screen item, to change how it looks
on this slide, not the primitive itself:

```yaml title="deck.yaml"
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

## Steps

A `- step` line splits a frame into clicks. Every item after it appears on the next click.

```yaml title="deck.yaml"
- frame:
    - latex: What is a bunny?
      id: question
      at: question
    - step
    - latex: A mesh with ears.
      below: question
```

## Keyframes

A `keyframe:` gives a name to a slide, so that an [animation](../../Primitives/Animation#keyframes) can start there, with `t.afterKeyframe("pipeline_shown")` for instance. It still works when you add or move slides.

```yaml title="deck.yaml"
- image: usual_pipeline.png
- step
- keyframe: pipeline_shown
- image: reconstruction.png
```

## A template on every frame

`template:`, beside `slides:`, lists items added to every frame, behind the frame's own items. Use `no_template` to leave them out of a frame.

```yaml title="deck.yaml"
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

A footer stays still during a slide change, instead of fading out and in. A template cannot contain a `- step`.

## Bonus slides

Write `- bonus` between two frames to keep extra slides for the questions. The slides after it are not counted in the slide number.

```yaml title="deck.yaml"
slides:
  - frame:
      - title: Thank you!
  - bonus
  - frame:
      - title: More results
```

## Named groups

To use the same items on several frames, write them once beside `slides:`, under a name of your choice. Write this name in a frame to insert the items there. A group is a list of items, or has `params:` and `items:` if it takes arguments:

```yaml title="deck.yaml"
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

## Background

`background:` sets the [background color](../../Primitives/colors#background) from that frame on:

```yaml title="deck.yaml"
- background: bg              # a named color
- background: [0.05, 0.05, 0.08]
```

## Referencing items : ids and groups

To change an item later, give it a name with `id:`. Without an `id:`, its name is the filename of the image without extension, the name of the object, or `title`. Two items written the same way are two different items, unless they have the same `id:`.

You can also put any item in a group with `group: name`. An operation on a group applies to each of its items. A group has no position of its own.

```yaml title="deck.yaml"
- formula: \mathcal{S}
  id: isurf
- latex: a remark
  group: side_notes
```

## Operations

After a `- step` (or in a later frame), you can change existing items:

```yaml title="deck.yaml"
- step
- remove: [old_fig, side_notes]   # item ids or groups, or a group call's id
- isurf                           # shows it again, where it was last placed
- replace: fig
  with: {image: better_fig.png}
- set: isurf                      # move an existing item,
  at: new_label                   # with an animation
- set: fig                        # or change its look without moving it,
  alpha: 0.3                      # any of the state fields above
  rot: -20
```

!!! warning "Typos"
    Unknown keys are reported in the terminal. If an item does not move where you expect, check the indentation. A field must be aligned with the first key after its item's dash.
