---
title: Basics
---
- [Image & Gif](../images)
- [Video & Webcam](../video)
- [Latex](../Latex/latex)
- [Shapes & arrows](../shapes)
- [Step by step code](../code)
- [Plots](../plots/board)
- [Shader](../Shader/basics)

Screen primitives are drawn in 2D, on top of the 3D scene. In a deck, they all take the same keys:

```yaml title="deck.yaml"
- image: fig.png
  at: fig                 # a label, to drag it with the mouse
  alpha: 0.5              # opacity
  rot: 20                 # rotation, in degrees
  zoom: 1.5               # scales it on this slide
  depth: 1                # drawn above lower depths, 0 by default
```

See [Placement](../../placement/placement) for the other ways to place them.

Primitives are drawn in the order you add them to the slide, so the last one is on top. To change this order, use `depth:`, or `setDepth` in C++.
