---
title: Polyscope Quantities
---

The most appealing feature of polyscope is arguably being able to visualize all kinds of fields (of scalars or vectors).

<video src="../../static/quantities.mp4" muted autoplay loop controls width="100%" >
</video>

During a presentation, you often want to show a quantity after the primitive it belongs to. Add it as usual in polyscope, then [register](../../deck/objects) it as its own object:

```c++ title="main.cpp"
auto spot = Mesh::Add("spot.obj");
vec p = spot->getVertices()[0];
Vec d = spot->eval([=](const vec& x) { return (x - p).norm(); });
auto q = spot->pc->addVertexDistanceQuantity("distance", d);
q->setColorMap("viridis"); // q is the polyscope quantity

deck.registerObject("spot", spot);
deck.registerObject("distance", AddPolyscopeQuantity(q));
```

```yaml title="deck.yaml"
- object: spot
- step
- object: distance
```

It works with [all the quantities](https://polyscope.run/structures/surface_mesh/basics/) of polyscope, and in [Python](../../deck/python#polyscope). To animate the values, use `updateData` in an [updater](../Animation).

A mesh shows one scalar field at a time, so `remove:` the current one before the next. For a scalar field that appears smoothly, use [`MeshScalarField`](../Mesh#scalar-fields).
