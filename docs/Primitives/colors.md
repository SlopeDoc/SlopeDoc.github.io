---
title: Colors
---

Anywhere Slope asks for a color, you can give it a fixed one:

```cpp
show << Background(0.1, 0.1, 0.12);
```

or a name, and then you can edit the color live:

```cpp
show << Background("bg");
box->color = Color("shape/clay");
```

A named color is a [tunable parameter](../../live/params) like any other. It appears in the Tuner (```A```).

You can also read a named color in a [snippet](../../live/snippets), or use it as a shader uniform. A snippet with the name of a color replaces that color:

```lua title="snippets.lua"
--- shape/clay
local h = 0.5 + 0.5 * math.sin(t.from_begin)
return vec4(h, 0.3, 1 - h, 1)
```

## Background

When you set the background on a slide, the next slides keep it until you change it again.

```cpp
show << Background("bg");        // a named color, tuned live
show << Background(1, 1, 1);     // or a literal
```

```yaml title="deck.yaml"
- background: bg
- background: [0.05, 0.05, 0.08]
```
