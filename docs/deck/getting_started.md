---
title: Getting started
---

<video src="../../static/live_deck.mp4" muted autoplay loop controls playsinline width="100%"></video>

## The deck system

While you can build all your slides in pure C++, you have to recompile each time you want to see an update.
This can be frustrating for simple slide creation like text, math and images. To avoid this, you can instead build your presentation
fully interactively without having to recompile most of the time.

A deck presentation has three parts, split by how often you edit them:

- **composition** (which content, on which slide, at which position) is in a `deck.yaml` file, **hot-reloaded** while the presentation runs;
- **animation** settings are next to it, in [tunable parameters](../../live/params) for the constants and [Lua snippets](../../live/snippets) for the logic. Both are reloaded when you save;
- **computation** (meshes, solvers, simulation steps) stays in C++. You *register objects* to make them available in the deck.

Only the last part needs a rebuild. If you edit the deck, a snippet, a latex definition or a saved camera, you see the change on the next frame.

### A minimal deck project

```c++
#include "slope.h"

using namespace slope;

DeckLoader deck;

int main(int argc, char** argv) {
    deck.init("my_talk", "deck.yaml", argc, argv);

    // C++-defined content, referenced by name in the deck
    deck.registerObject("spot", [](){ return Mesh::Add("spot.obj"); });

    deck.run();
    return 0;
}
```

and next to it, a `deck.yaml`:

```yaml
slides:
  - frame:
      - title: My talk
      - latex: it starts \emph{here}
        at: [0.5, 0.6]
  - frame:
      - title: A mesh, from C++
      - object: spot
      - step
      - latex: the cow is called Spot
        at: spot_name       # a label, to drag it with the mouse
```

`init` also loads a latex definitions file (see [dynamic latex](../../Primitives/Latex/dynamic), only useful in pure C++) and a latex preamble, and hot-reloads both. Give their paths at the top of the deck with the `latex:` and `commands:` keys. Without these keys, slope uses the project's `latex.json` and `commands.tex` if they exist. `snippets:` gives the [Lua file or files](../../live/snippets) used by the deck.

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

### Deck settings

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

### What hot reload watches

| File | Effect when edited |
| --- | --- |
| `deck.yaml` | the slides are recomposed in place |
| `preamble:` or `config:` in the deck | the same, and formulas are recompiled if the preamble changed |
| latex definitions file | edited entries are recompiled, and the slides are recomposed |
| latex preamble file | every formula is recompiled |
| saved camera views | the view is reloaded |
| `views/params.json` | [tunable parameters](../../live/params) are updated |
| a [snippet](../../live/snippets) file | the snippets are reloaded, and used from the next frame |

Next: the full [deck format](../deck_format), and [registering C++ objects](../objects).
