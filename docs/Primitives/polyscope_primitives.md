---
title: Basics
---
- [Transforms](../transforms)
- [Point cloud](../point_cloud)
- [Mesh](../Mesh)
- [Curves, surfaces and points](../snippet_objects) from snippets
- Curve3D
- [Camera view](../camera)
- [Viewports](../viewports)
- [Shadows](../shadows)
- [Polyscope quantities](../quantities)

Polyscope primitives are all in the same 3D scene. In a deck, they all (`mesh`, `cloud`, `curve`, `surface` and `point`) take the same keys:

```yaml title="deck.yaml"
- mesh: bunny.obj
  at: bunny                 # a label, to move it with the gizmos
  color: "#d08040"          # [r, g, b], "#rrggbb", or a name to tune it live
  alpha: 0.5                # opacity
```

They also take a [`transform:`](../transforms), `in:` for [viewports](../viewports) and [`no_shadow`](../shadows#removing-shadows). An `object:` takes the same keys, except `color:`.

## In C++

You can change all the properties of the polyscope object, then [register](../../deck/objects) the primitive:

``` c++ title="main.cpp"
auto M = Mesh::Add("bunny.obj");
M->pc->setSurfaceColor(glm::vec3(1,0,0));
deck.registerObject("red_bunny", M);
```

??? note "```setColor(const Color& c)```"
    - ```Color(r, g, b)```, or ```Color("name")``` to read a [parameter](../../live/params) or a [snippet](../../live/snippets) variable, so the color can be tuned or animated.
