---
title: Point Clouds
---

<video src="../../static/point_cloud.mp4" muted autoplay loop width="100%" >
</video>

What would we do without point clouds? You can load one as simple as:

```yaml title="deck.yaml"
- cloud: scan.ply       # a .ply or .obj file, relative to the data path
  at: scan              # a label, to move it with the gizmos
  radius: scan_radius   # a number, or a name to tune it live
  normalize: true       # rescale the cloud to fit the scene
  color: [0.2, 0.4, 0.8]
```

It also takes a [`transform:`](../transforms), like every [polyscope primitive](../polyscope_primitives).

For a single point, use `point:`, which follows a [snippet variable](../snippet_objects#points).

## In C++/Python

If you compute the points, create the cloud in C++/Python and [register](../../deck/objects) it:

=== "C++"

    ```c++ title="main.cpp"
    vecs X(1000);
    for (auto& x : X)
        x = vec::Random().normalized(); // points on a sphere

    deck.registerObject("sphere", PointCloud::Add(X, 0.01));
    ```

=== "Python"

    ```python title="talk.py"
    X = np.random.randn(1000, 3)
    X /= np.linalg.norm(X, axis=1, keepdims=True)  # points on a sphere

    deck.registerObject("sphere", slope.PointCloud.Add(X, 0.01))
    ```

You can then show it with `- object: sphere`. To move the points, use an [updater](../Animation).

??? note "```c++ PointCloud::Add(const vecs& X,scalar radius = -1); ```"
    - ```const vecs& X``` ```std::vector<Eigen::Vector3d>```
    - ```float radius``` radius of the points, in scene units. If not set, polyscope's default radius is used. It can also be the name of a [parameter](../../live/params) or a [snippet](../../live/snippets) variable, to tune it live.

??? note "```c++ PointCloud::Add(const std::string& file,scalar radius = -1); ```"
    - ```const std::string& file``` a ```.ply``` or ```.obj``` file, only its vertices are read

A single point has more features:

??? note "```c++ Point::Add(const vec& x,scalar radius = 0.05); ```"
??? note "```c++ Point::Add(const DynamicParam& x,scalar radius = 0.05); ```"
    - ```DynamicParam = std::function<vec(TimeObject)>```, or a Python function of `t`. It gives a position that changes over time (a shortcut for the point's [updater](../Animation))
??? note "```VectorQuantityPtr Point->addVector(const vec& v)```"
    - attaches a vector to the point, see [polyscope quantities](../quantities)
