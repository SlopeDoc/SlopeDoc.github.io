---
title: Deck files & settings
---

## Files

`deck.init` also loads a latex definitions file (see [dynamic latex](../../Primitives/Latex/dynamic), only useful in pure C++) and a latex preamble, and hot-reloads both. Give their paths at the top of the deck with the `latex:` and `commands:` keys. Without these keys, slope uses the project's `latex.json` and `commands.tex` if they exist. `snippets:` gives the [Lua file or files](../../live/snippets) used by the deck.

```yaml
latex: my_definitions.json
commands: my_preamble.tex
snippets: snippets.lua
slides:
  - ...
```

You can also write latex preamble lines directly in the deck with `preamble:`, as a string or a
list of lines. They are added to those of `commands.tex`, and hot-reloaded too.

```yaml
preamble:
  - \usepackage{libertine}
```

## Settings

`config:` sets the values used in all frames, like the title size.

```yaml
config:
  title_scale: 1.5        # scale of title items
  latex_scale: 1.0        # default scale of latex, formula and algo items
  box_roundness: 1.0      # corner radius of boxes
  margin: 0.06            # gap the edge anchors leave, one number or [x, y]
  top: [0.5, 0.1]         # where at: TOP puts an item
  center: [0.5, 0.5]
  bottom: [0.5, 0.9]
```

## What hot reload watches

| File | Effect when edited |
| --- | --- |
| `deck.yaml` | the slides are recomposed in place |
| `preamble:` or `config:` in the deck | the same, and formulas are recompiled if the preamble changed |
| latex definitions file | edited entries are recompiled, and the slides are recomposed |
| latex preamble file | every formula is recompiled |
| saved camera views | the view is reloaded |
| `views/params.json` | [tunable parameters](../../live/params) are updated |
| a [snippet](../../live/snippets) file | the snippets are reloaded, and used from the next frame |
