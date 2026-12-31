---
title: Getting started & Good practices
---

<video src="../../static/live_deck.mp4" muted autoplay loop controls playsinline width="100%"></video>

## The deck system

While you can build all your slides in [pure C++](../../tutorial) (deprecated), you have to recompile each time you want to see an update.
This can be frustrating for simple slide creation like text, math and images. To avoid this, you can instead build your presentation
fully interactively without having to recompile most of the time.

A deck presentation has three parts, split by how often you edit them:

- **composition** (which content, on which slide, at which position) is in a `deck.yaml` file, **hot-reloaded** while the presentation runs;
- **animation** settings are next to it, in [tunable parameters](../../live/params) for the constants and [Lua snippets](../../live/snippets) for the logic. Both are reloaded when you save;
- **computation** (meshes, solvers, simulation steps) stays in C++. You *register objects* to make them available in the deck. You can also write this part in [Python](../python), with the same deck. Then there is nothing to rebuild, and the script is hot-reloaded too.

Only C++ code needs a rebuild. If you edit the deck, a snippet, a latex definition or a saved camera, you see the change on the next frame.

### A minimal deck project

=== "main.cpp"

    ```c++ title="main.cpp"
    #include "slope.h"

    using namespace slope;

    DeckLoader deck;

    int main(int argc, char** argv) {
        deck.init("my_talk", "deck.yaml", argc, argv);

        // C++-defined content, referenced by name in the deck
        auto spot = Mesh::Add("spot.obj");
        auto shape = Snippet::fn<vec(vec)>("shape");
        spot->updater = [=](TimeObject t) {
            spot->pc->updateVertexPositions(spot->eval(shape));
        };
        deck.registerObject("spot", spot);

        deck.run();
        return 0;
    }
    ```

=== "deck.yaml"

    ```yaml title="deck.yaml"
    snippets: snippets.lua
    slides:
      - frame:
          - title: My talk
            at: TOP
          - latex: it starts \emph{here}
            at: start             # a label, to drag it with the mouse
      - frame:
          - title: A mesh, from C++
            at: TOP
          - object: spot
            at: spot              # moved with the gizmos
          - step
          - keyframe: flat        # the animation starts here
          - latex: the cow is now flat
            at: caption
            color: palette/result # chosen in the Tuner
    ```

=== "snippets.lua"

    ```lua title="snippets.lua"
    --- shape
    local a = param("spot/flatness", 0.8, 0, 1) * t.sinceKeyframe("flat")
    return function(p)
      return vec3(p.x, p.y, (1 - a) * p.z)
    end
    ```

## Good practices

The example above already follows most of them:

- **Compose in the deck.** Keep C++ or Python for what has to be computed.
- **Keep the documentation open.** Press ``E`` to open the in-app [editor](../../live/editor), and check `documentation`. The panel describes the deck keys, the shader functions or the Lua functions, depending on the file you edit.
- **Avoid hard coding.** Positions written as numbers have to be guessed, so set them live instead. Give each item its own [label](../../placement/persistant_placement) and drag it, move 3D objects with the [gizmos](../../Primitives/transforms#persistent-transform-and-live-editing) (``T``), and save the [camera](../../Primitives/camera) with ``C``. You can also edit the [viewports](../../Primitives/viewports#placing-a-viewport) and the [sun](../../Primitives/shadows#editing-a-sun) live. Press ``Ctrl+S`` to save your changes.
- **Give each frame a [title](../../Primitives/Latex/titles).** ``Tab`` then lists them, so you can jump to any slide when someone asks a question.
- **Animate from [keyframes](../deck_format#keyframes)**, not from slide numbers. You can then add or move slides without changing the animation.
- **Tune while it runs.** Make a constant a [parameter](../../live/params), and a motion a [snippet](../../live/snippets).
- **Commit the `views` folder** with your talk. It contains your positions, cameras and parameters.
- **Prepare for the day.** Time yourself with [`--rehearse`](../../presenter/timings), and in case something goes wrong, keep a [PDF](../../presenter/export) and host a [web export](../../presenter/export_web) on your website. You can then give the talk from any browser, and people can play with your slides afterwards.

Next: the [deck format](../deck_format), [registering C++ objects](../objects), or [Python decks](../python).
