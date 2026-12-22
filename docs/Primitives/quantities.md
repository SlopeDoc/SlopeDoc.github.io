---
title: Polyscope Quantities
---

The most appealing feature of polyscope is arguably being able to visualize all kinds of fields (of scalars or vectors).

During a presentation, you often want to show a quantity at a different moment than the primitive it belongs to.

You can do it like this:

```c++

    auto mesh = Mesh::Add("bunny.obj");

    Vec V = // some scalar field of size = nb vertex;

    auto sf = mesh->pc->addVertexScalarQuantity("some field",V);

    sf->q->setColorMap("viridis"); //access polyscope structure

    auto field = AddPolyscopeQuantity(sf);

    // displays mesh first, then the scalar field
    show << mesh << inNextFrame << field;

```


