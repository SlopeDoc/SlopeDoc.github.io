---
title: Mesh
---

What would we do without meshes? You can load one either from a file or a handmade one:


### Builders

??? note "```c++ Mesh::Add(std::string path, float scale,bool smooth = true); ```"
    - ```std::string path``` if relative then look in [data path](../../options).
    - ```float scale``` scale 
    - ```bool smooth``` polyscope shading mode (if false then visible edges)


??? note "```c++ Mesh::Add(const vecs& V,const faces& F, bool smooth = true); ```"
    - ```const vecs& V``` vecs = ```std::vector<Eigen::Vector3d>```.
    - ```const faces& F``` faces = ```std::vector<std::vector<size_t>```.
    - ```bool smooth``` polyscope shading mode (if false then visible edges)

## Scalar fields

You can display a scalar field with [Quantities](../quantities), as for any field.
But slope also has its own scalar field, which appears and disappears smoothly.

??? note "```c++ MeshScalarField::Add(const Mesh::MeshPtr& mesh, const std::string& name, const Vec& values, const std::string& colormap = 'viridis'); ```"
    - ```const Mesh::MeshPtr& mesh``` the mesh the field is on.
    - ```const std::string& name``` the quantity name, as polyscope shows it.
    - ```const Vec& values``` one value per vertex (```scalars``` also accepted).
    - ```const std::string& colormap``` any polyscope colormap.

    ```void setBaseline(scalar v)``` the value every vertex starts from,
      the field's minimum by default.


    ```scalar color_split``` the mesh first fades to the
      colour ```colormap(baseline)```, then the field grows, so that the colour does not
      change suddenly. This is the fraction of the intro used for the fade, ```0``` for no fade.



## Deck format

```yaml
- mesh: bunny.obj       # the obj file, relative to the data path
  at: bunny_transform   # a persistent transform label, not a screen position
  smooth: false         # polyscope shading mode, false shows the edges
  normalize: true       # rescale the mesh to fit the scene
  color: "#d08040"
```

It also takes a `transform:`, like every [scene item](../polyscope_primitives#deck-format).
