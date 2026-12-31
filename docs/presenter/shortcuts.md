---
title: Keyboard shortcuts
---

While a presentation is running, Slope reacts to the keys below.

### Navigation

| Key | Action |
| --- | --- |
| ``→`` right arrow | Next slide, or start the slide's [timed pause](../pause) if it has one |
| ``←`` left arrow | Previous slide |
| ``↓`` down arrow | Skip to the next slide **without** transition |
| ``Tab`` | Slide menu: jump to any slide and read [rehearsal timings](../timings) |

### Interactive placement

These keys act on [persistent screen primitives](../../placement/persistant_placement).

| Key / mouse | Action |
| --- | --- |
| ``Ctrl`` + left click | Pick the primitive under the cursor. Click again on the same spot to cycle through the primitives below it |
| drag | Move the picked primitive (light-blue guides snap it to other primitives) |
| mouse wheel | Scale the picked primitive |
| ``Shift``+wheel | Change the alpha of the picked primitive |
| ``Ctrl``+wheel | Rotate the picked primitive |
| ``H`` | Center it horizontally |
| ``V`` | Center it vertically |
| ``Ctrl`` + ``Shift`` + left click | Add the primitive to the selected group, or remove it |
| ``Ctrl`` + ``Shift`` + drag | Draw a selection box. Every primitive entirely inside it joins the group |
| left drag (with a group selected) | Move the whole group, keeping its spacing (a short click clears the selection) |
| ``Ctrl`` + ``Z`` | Undo the last move |
| ``Ctrl`` + ``S`` | Save all dragged positions and edited [parameters](../../live/params) to disk |
| ``T`` | Edit the transforms of 3D objects with gizmos |
| ``B`` | Show the borders of the [viewports](../../Primitives/viewports#placing-a-viewport), and drag them to resize |

### Tools & windows

| Key | Action |
| --- | --- |
| ``C`` | Save the current camera view, or the one of the viewport under the mouse |
| ``D`` | Polyscope GUI |
| ``L`` | Reload LaTeX (hot reload) |
| ``E`` | [Editor](../../live/editor) for every hot-reloaded file |
| ``N`` | Copy [a free label](../../placement/persistant_placement#a-name-for-a-new-item) to the clipboard, to name a new item |
| ``A`` | Tuner panel: [tunable parameters](../../live/params) of the current slide, and their handles |
| ``P`` | Screenshot (saved to ``/tmp/screenshot_*.png``) |
| ``R`` | Reset [rehearsal timings](../timings) |
| ``Space`` | Pause/resume the animations |
| ``M`` | Pause/resume the rehearsal timer |
