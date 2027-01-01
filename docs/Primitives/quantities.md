---
title: Polyscope Quantities
---

The most appealing feature of polyscope is arguably being able to visualize all kinds of fields (of scalars or vectors).

<video src="../../static/quantities.mp4" muted autoplay loop width="100%" >
</video>

During a presentation, you often want to show a quantity after the primitive it belongs to. Add it as usual in polyscope, then [register](../../deck/objects) it as its own object:

=== "C++"

    ```c++ title="main.cpp"
    auto spot = Mesh::Add("spot.obj");
    vec p = spot->getVertices()[0];
    Vec d = spot->eval([=](const vec& x) { return (x - p).norm(); });
    auto q = spot->pc->addVertexDistanceQuantity("distance", d);
    q->setColorMap("viridis"); // q is the polyscope quantity

    deck.registerObject("spot", spot);
    deck.registerObject("distance", AddPolyscopeQuantity(q));
    ```

=== "Python"

    ```python title="talk.py"
    spot = slope.Mesh.Add("spot.obj")
    V = spot.getVertices()
    d = np.linalg.norm(V - V[0], axis=1)
    q = spot.pc.add_vertex_distance_quantity("distance", d)
    q.set_color_map("viridis")  # q is the polyscope quantity

    deck.registerObject("spot", spot)
    deck.registerObject("distance", slope.AddPolyscopeQuantity(q))
    ```

```yaml title="deck.yaml"
- object: spot
- step
- object: distance
```

It works with [all the quantities](https://polyscope.run/structures/surface_mesh/basics/) of polyscope. To animate the values, use `updateData` in an [updater](../Animation), or [`update`](../../deck/python#polyscope) in Python.

A mesh shows one scalar field at a time, so `remove:` the current one before the next. For a scalar field that appears smoothly, use [`MeshScalarField`](../Mesh#scalar-fields).
