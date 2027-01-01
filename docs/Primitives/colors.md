---
title: Colors
---

<video src="../../static/colors.mp4" muted autoplay loop width="100%" >
</video>

Anywhere Slope asks for a color, you can give it a fixed one, or a name, and then you can edit the color live:

```yaml title="deck.yaml"
- mesh: bunny.obj
  color: "#d08040"        # fixed, also [r, g, b]
- mesh: spot.obj
  color: palette/spot     # a name, tuned live
```

A named color is a [tunable parameter](../../live/params) like any other. It appears in the Tuner (```A```).

You can also read a named color in a [snippet](../../live/snippets), or use it as a shader uniform. A snippet with the name of a color replaces that color:

```lua title="snippets.lua"
--- palette/spot
local h = 0.5 + 0.5 * math.sin(t.from_begin)
return vec3(h, 0.3, 1 - h)
```

## Background

When you set the background on a slide, the next slides keep it until you change it again.

```yaml title="deck.yaml"
- background: bg                   # a named color, tuned live
- background: [0.05, 0.05, 0.08]   # or fixed
```

## In C++/Python

`Color("name")` is the named color, and `Color(r, g, b)` a fixed one. In Python, write `slope.Color`:

=== "C++"

    ```c++ title="main.cpp"
    bunny->setColor(Color("palette/spot"));
    ```

=== "Python"

    ```python title="talk.py"
    bunny.setColor(slope.Color("palette/spot"))
    ```
