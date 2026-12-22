---
title: Persistent
---

Placing primitives on the screen by hand can be tedious, hence, you can instead assign a label to a primitive (possibly a different one per slide).

Select a labeled primitive with ```Ctrl+Left Click```, then move it with the mouse and scale it with the mouse wheel. While you drag, light-blue guides help you align its edges and center with the other primitives of the slide. Press ```H``` to center it horizontally and ```V``` to center it vertically.

You can also move several primitives **as a group**. Use ```Ctrl+Shift+Left Click``` to add a primitive to the selection or remove it, then drag with the left button to move them all together. A short click clears the selection.

Press ```Ctrl+S``` to save the new positions to disk, otherwise they are lost when you quit. If you quit (```Esc```) with unsaved positions, Slope asks you to confirm first.

```c++
    show << slope_logo->at("label1");
    show << inNextFrame << slope_logo->at("label2"); // will move from label1 pos to label2 pos
```

!!! warning "Warning"
    Labels should be unique. If two primitives have the same label, they share the same position (this can be useful to replace one with the other).


## A name for a new item

Finding a new name for every primitive can be hard. Press ```N``` and slope copies a name to the
clipboard. Paste it as the ```at:``` or ```id:``` of your next item.

The name is never one that the deck already uses, for a label or for an item.

```yaml
- formula: e^{i\pi} = -1
  at: moset               # pasted from the clipboard
```

While writing a [deck](../../deck/getting_started), use `--auto-suggest` to get
a new name in the clipboard each time you save:

```
./project_exe --project_path /home/.../slope_project --auto-suggest
```

In that case the whole ```at: moset``` line is copied.

<video src="../../static/persistant.mp4" muted autoplay loop controls width="100%" >
</video>


