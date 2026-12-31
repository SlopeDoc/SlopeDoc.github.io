---
title: Placement
---

Placing primitives on the screen by hand can be tedious, hence, you can instead assign a label to a primitive (possibly a different one per slide), and move it with the mouse:

```yaml title="deck.yaml"
- image: slope_logo.png
  id: logo
  at: label1
- step
- set: logo
  at: label2              # will move from label1 pos to label2 pos
```

<video src="../../static/persistant.mp4" muted autoplay loop controls width="100%" >
</video>

Select a labeled primitive with ```Ctrl+Left Click```, then move it with the mouse and scale it with the mouse wheel. While you drag, light-blue guides help you align its edges and center with the other primitives of the slide. Press ```H``` to center it horizontally and ```V``` to center it vertically.

You can also move several primitives **as a group**. Use ```Ctrl+Shift+Left Click``` to add a primitive to the selection or remove it, then drag with the left button to move them all together. A short click clears the selection.

Press ```Ctrl+S``` to save the new positions to disk, otherwise they are lost when you quit. If you quit (```Esc```) with unsaved positions, Slope asks you to confirm first.

Labels should be unique. If two primitives have the same label, they share the same position (this can be useful to replace one with the other).

## A name for a new item

Finding a new name for every primitive can be hard. Press ```N``` and slope copies a name to the
clipboard. Paste it as the ```at:``` or ```id:``` of your next item.

The name is never one that the deck already uses, for a label or for an item.

```yaml title="deck.yaml"
- formula: e^{i\pi} = -1
  at: moset               # pasted from the clipboard
```

Use `--auto-suggest` to get a new name in the clipboard each time you save:

```
./project_exe --project_path /home/.../slope_project --auto-suggest
```

In that case the whole ```at: moset``` line is copied.

## Common positions

There are shortcuts for the edges and the corners of the window:

```yaml title="deck.yaml"
- title: Placement
  at: TOP                 # TOP | CENTER | BOTTOM
- image: logo.png
  at: BOTTOM_RIGHT        # flush to an edge or a corner
  offset: [0, -0.05]      # shifts any placed item, so items can share a label
- formula: x^2
  at: [0.5, 0.4]          # half of the width and 40% of the height, from the top-left
```

`TOP_LEFT`, `TOP_RIGHT`, `BOTTOM_LEFT`, `BOTTOM_RIGHT`, `LEFT` and `RIGHT` put
the item against that edge or corner of the window, at a distance set by `config: margin`.
The distance is measured from the border of the item, so items of different sizes line up.

If you give no placement, an `image` item gets a label made from its filename, so you can always drag it.

## Next to another item

Primitives can be placed with respect to another one:

```yaml title="deck.yaml"
- latex: I'm A
  id: A
  at: A
- latex: I follow A
  below: A                # below/above/right_of/left_of another item
  padding: 0.03
```

If the reference moves, the other one follows:

<video src="../../static/relative.mp4" autoplay muted loop style="display: block; margin: auto; width: 200px; height: auto;">
</video>

An item can also follow a [moving point](../tracking), or be placed [in the 3D scene](../world_planes).

## In C++

You can register an object with its label, `deck.registerObject("logo", logo->at("label1"))`. For the other placement functions, see [pure C++](../../workflow/primitives#placement).
