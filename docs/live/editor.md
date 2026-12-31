---
title: In-app editor
---

<video src="../../static/live_editor.mp4" muted autoplay loop controls playsinline width="100%"></video>

## Editing a file without changing window

Everything slope hot-reloads is a text file, and `E` opens an editor on those
files inside the running presentation. You can correct a shader, retype a line of
pseudocode or add a slide to the deck, without a text editor.

The list on the left shows every hot-reloaded file, that is the deck, the latex definitions and
preamble, [Lua snippets](../snippets), [shader](../../Primitives/Shader/basics)
sources and their includes, and the files shown as
[code or pseudocode](../../Primitives/code).

Your changes appear when you save the file, on the next frame, exactly as with an
external editor.

### Keys

| Key | Action |
| --- | --- |
| `E` | open and close the editor |
| `Ctrl` + `S` | save the open file, which reloads it |
| `Ctrl` + `/` | comment or uncomment the selected lines, in the language of the file |
| `Tab` / `Shift` + `Tab` | indent or dedent the selected lines, by two spaces |
| `Enter` | a new line, indented like the one it ends |
| `Ctrl` + `C` / `X` / `V` | copy, cut, paste |
| `Ctrl` + `N` | type a label name that no item uses yet, for a new `at:` or `id:` |
| `Escape` | leave the text field, then close the window |

The `size` slider scales the editor font. Syntax highlighting works for the same
languages as the [code primitive](../../Primitives/code#languages).
Long lines wrap.

### Finding a frame

The editor opens the deck at the frame currently shown. For a yaml file, the titles of
the frames are listed below the file list. Click one to go to that frame, both in the
editor and in the presentation.

### Documentation

The `documentation` checkbox opens a panel with the deck keys and items, the shader
library functions or the Lua built-ins, depending on the open file. Type in its
filter to find a key.

### Files that do not exist yet

If the deck names a file that does not exist, the list shows it in grey, with a
**Create file** button. Write `shader: new.glsl` in the deck, then create the
file from the list.
