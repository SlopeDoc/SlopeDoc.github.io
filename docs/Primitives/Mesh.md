---
title: Mesh
---

<video src="../../static/mesh.mp4" muted autoplay loop width="100%" >
</video>

What would we do without meshes? You can load one from a file, directly in the deck:

```yaml title="deck.yaml"
- mesh: bunny.obj       # the obj file, relative to the data path
  at: bunny             # a label, to move it with the gizmos
  smooth: false         # polyscope shading mode, false shows the edges
  normalize: true       # rescale the mesh to fit the scene
  color: "#d08040"
```

It also takes a [`transform:`](../transforms), like every [polyscope primitive](../polyscope_primitives).

## In C++

If you want to compute a mesh or deform it, create it in C++ and [register](../../deck/objects) it:

```c++ title="main.cpp"
auto bunny = Mesh::Add("bunny.obj");
deck.registerObject("bunny", bunny);
```

You can then show it with `- object: bunny`. To deform it, call `updateMesh` in an [updater](../Animation#in-c), with the new positions of the vertices:

```c++ title="main.cpp"
vecs V = bunny->getVertices();   // the positions at rest
bunny->updater = [bunny, V](TimeObject t) {
    vecs X = V;
    for (auto& x : X)
        x(2) *= 1 + 0.2 * std::sin(t.inner_time);
    bunny->updateMesh(X);
};
```

??? note "```c++ Mesh::Add(const std::string& path, bool smooth = true); ```"
    - ```const std::string& path``` if relative then look in [data path](../../options).
    - ```bool smooth``` polyscope shading mode (if false then visible edges)

??? note "```c++ Mesh::Add(const vecs& V, const Faces& F, bool smooth = true); ```"
    - ```const vecs& V``` vecs = ```std::vector<Eigen::Vector3d>```.
    - ```const Faces& F``` Faces = ```std::vector<std::vector<size_t>>```.
    - ```bool smooth``` polyscope shading mode (if false then visible edges)

## Scalar fields

You can display a scalar field with [Quantities](../quantities), as for any field.
But slope also has its own scalar field, which appears and disappears smoothly:

```c++ title="main.cpp"
Vec height = bunny->eval([](const vec& x) { return x(1); });
deck.registerObject("height", MeshScalarField::Add(bunny, "height", height));
```

```yaml title="deck.yaml"
- object: bunny
- step
- object: height
```

??? note "```c++ MeshScalarField::Add(const Mesh::MeshPtr& mesh, const std::string& name, const Vec& values, const std::string& colormap = 'viridis'); ```"
    - ```const Mesh::MeshPtr& mesh``` the mesh the field is on.
    - ```const std::string& name``` the quantity name, as polyscope shows it.
    - ```const Vec& values``` one value per vertex (```scalars``` also accepted).
    - ```const std::string& colormap``` any polyscope colormap.

    ```void setBaseline(scalar v)``` the value every vertex starts from,
      the field's minimum by default.

    ```scalar color_split``` the mesh first fades to the
      color ```colormap(baseline)```, then the field grows, so that the color does not
      change suddenly. This is the fraction of the intro used for the fade, ```0``` for no fade.
