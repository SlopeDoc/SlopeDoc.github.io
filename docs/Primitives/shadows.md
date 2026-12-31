---
title: Shadows
---

Shadows are not necessary but it's always a plus and might improve readability!

<video src="../../static/shadows.mp4" muted autoplay loop controls width="100%" >
</video>

```yaml
- mesh: bunny.obj
- sun: morning          # a new name creates a sun
  floor: auto           # an invisible floor under the objects
```

The next slides keep this sun until you add another one.

## Editing a sun

Press ``A`` to edit the direction and the settings of the sun in the [Tuner](../../live/params), then ``Ctrl+S`` to save them. You can also write the settings in the deck, under `sun:`

| Setting | | Default |
| --- | --- | --- |
| `darkness` | 0 for no shadow, 1 for black shadows | 0.5 |
| `softness` | blur of the edges, 0 for sharp edges | 1 |
| `floor` | `none`, `auto` or a height | none |

Each value can also be the name of a parameter or a [snippet](../../live/snippets) variable.

The group `sun` of the Tuner contains the settings shared by all the suns. A sun uses them until you edit its own.

## The floor

The floor is an invisible plane that receives the shadows. With `auto`, slope places it under the lowest object when the slide starts. If your objects move up and down, give a height instead, for example `floor: -0.6`.

The floor is horizontal for the camera. To choose another direction, use `floor_up: [0, 0, 1]`.

## Moving the sun

With `fly:`, the sun moves from its previous direction to the new one:

```yaml
- sun: morning
- step
- sun: evening
  from: [1.2, 0.3, 0.9]   # its first direction, which you can then edit in the Tuner
  fly: 2                  # in 2 seconds
```

Without `fly:`, the old shadows fade out and the new ones fade in.

The direction can also be given by a snippet, for a sun that moves during the slide:

```lua title="snippets.lua"
--- day
return vec3(math.cos(0.3 * t.from_begin), math.sin(0.3 * t.from_begin), 1)
```

```yaml title="deck.yaml"
- sun: day
```

## Removing shadows

```yaml
- sun: none             # no more shadows
  only_here             # on this slide only, the next frames use the previous sun
- mesh: arrow.obj
  no_shadow             # this object casts no shadow
```

A transparent object casts a lighter shadow.

## One sun for the whole deck

To use the same sun on every slide, write it in `config:`

```yaml
config:
  sun: {name: morning, softness: 1.5, floor: auto}
```

A frame can still use another sun.

## In C++

```c++
show << Sun::Add("morning");                  // edited in the Tuner
show << Sun{.from = vec(-1, 0, 1), .fly = 2}; // a fixed direction
show << Sun{.off = true, .only_here = true};  // no shadows on this slide
show << NoShadow(mesh->at("spot"));           // this object casts no shadow
```
