---
title: Stacks
---

## Vertical stacks

```Stack2D``` lays out screen primitives below one another with uniform spacing, the whole block centered on a single *handle*. The layout is recomputed every frame, so it follows drag edits of the handle and size changes of the children (hot-reloaded latex...).

```c++
auto stack = Stack2D::Add("column");   // label handle : draggable as one unit
show << stack->at("column");

stack->addChild(paragraph1);
show << stack->place(paragraph1);
stack->addChild(paragraph2);
show << inNextFrame << stack->place(paragraph2);  // registered now :
                                                  // space is reserved
```

The stack keeps space for **all** its children, even those not visible yet. A child that appears at a later step fades in at its final position, and the others do not move.

The stack itself draws nothing, but it is a screen primitive, so arrows and [enclosing boxes](../shapes) can target the whole block.

| Field | Effect |
| --- | --- |
| `spacing` | vertical gap between children, relative units |
| `align` | `LEFT`, `CENTER` or `RIGHT` |
| `handle` | block center, a label makes the block drag-editable |

In a deck, stacks are the `stack:` item, [below](#deck-format).

## Deck format

```yaml
- stack:                    # children laid out below one another
    - latex: first paragraph
    - step                  # space is reserved from the start, so
    - latex: appears later   # children already shown never move
  at: column_handle
  spacing: 0.02
  align: left               # left | center | right
```
