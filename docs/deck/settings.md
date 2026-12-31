---
title: Deck files & settings
---

## Files

A deck can use other files. Give their paths at the top. They are all hot-reloaded:

```yaml title="deck.yaml"
latex: my_definitions.json
commands: my_preamble.tex
snippets: snippets.lua
slides:
  - ...
```

- `commands:` is a latex preamble, for your packages and commands. By default, slope uses `commands.tex` if it exists.
- `snippets:` is the [Lua file or files](../../live/snippets) used by the deck.
- `latex:` is a file of latex definitions, only useful in [pure C++](../../Primitives/Latex/dynamic). By default, slope uses `latex.json` if it exists.

You can also write the latex preamble directly in the deck with `preamble:`, as a text or a
list of lines. It is added to `commands.tex`:

```yaml title="deck.yaml"
preamble:
  - \usepackage{libertine}
```

## Settings

`config:` sets the values used in all frames, like the title size.

```yaml title="deck.yaml"
config:
  title_scale: 1.5        # scale of title items
  latex_scale: 1.0        # default scale of latex, formula and algo items
  box_roundness: 1.0      # corner radius of boxes
  margin: 0.06            # distance to the edges of the window, one number or [x, y]
  top: [0.5, 0.1]         # where at: TOP puts an item
  center: [0.5, 0.5]
  bottom: [0.5, 0.9]
```

## What hot reload watches

| File | Effect when edited |
| --- | --- |
| `deck.yaml` | the slides are updated |
| `preamble:` or `config:` in the deck | the same, and formulas are recompiled if the preamble changed |
| latex definitions file | edited entries are recompiled, and the slides are updated |
| latex preamble file | every formula is recompiled |
| saved camera views | the view is reloaded |
| `views/params.json` | [tunable parameters](../../live/params) are updated |
| a [snippet](../../live/snippets) file | the snippets are reloaded, and used from the next frame |
