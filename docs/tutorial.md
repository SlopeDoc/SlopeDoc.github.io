---
title: Step by step example
---

Let's create a simple set of slides, in the full C++ way, to illustrate the global behavior of the library.

!!! warning "Deprecated"
    Writing the slides in pure C++ gives you full control, but most slides don't need it. Use a [deck](../deck/getting_started/) instead, and keep C++ for the [objects](../deck/objects/) you show in it.

## Simple template

A simple & clean template for a project could be like this:
``` c++
#include "slope.h"

using namespace slope;
Slideshow show;


void init () {
    Latex::UsePackage("libertine"); // set font
    LatexLoader::Init("text.json"); // set latex source

}

int main(int argc,char** argv) {
    show.init("A simple project",argc,argv);
    init();
    show.run();
    return 0;
}
```
```Latex::UsePackage``` adds the *libertine* package to every latex file, which sets the font of the text and formulas. ```LatexLoader::Init("text.json")``` gives the file that holds the text, so that it can be [hot-reloaded](../Primitives/Latex/dynamic). You will edit your text many times, even simple text, so hot reloading is always a good idea.

To compile faster, you can put each group of slides in its own cpp file, so that an edit does not recompile everything. Here we keep everything in one file to stay clear.


## Titles

[Titles](../Primitives/Latex/titles) are essential in a presentation. In slope they also name each group of slides, so you can jump between groups. They are larger than standard text, and a slide has only one. Let's show the title at the center first, then move it to the top on the next slide.

``` c++
    show << Title("The moon and the tides")->at(CENTER);
    show << inNextFrame << TOP;
```

```TOP``` on its own applies to the last primitive inserted. Here it is the same as:

``` c++
    auto title = Title("The moon and the tides");
    show << title->at(CENTER);
    show << inNextFrame << title->at(TOP);
```

## Primitives and camera

Everything you show in slope is a primitive. There are [screen primitives](Primitives/screen_primitives.md), drawn in 2D on the screen, and [Polyscope primitives](Primitives/polyscope_primitives.md), in the 3D scene. Let's start by adding a sphere:

``` c++
    // adding a mesh
    auto planet = Mesh::Add("sphere.obj");
    show << planet;
    planet->pc->setSurfaceColor(glm::vec3(0.5,0.6,1));
```

At this point, you should get this:
<video src="../static/tuto1.mp4" muted autoplay loop controls width="100%" >
</video>

Move the camera as usual in polyscope, then press ```c``` to save the view. Here we save it as ```view1``` and add it to the slide:
``` c++
    show << CameraView::Add("view1");
```

## Text and hot-reloading

Now let's add text, by editing the latex source file, here ```text.json```:
=== "main.cpp"
    ``` cpp
        show << LatexLoader::LoadWithAnchor("moon1");
    ```
=== "text.json"
    ```json
    {
        "moon1":[0,"The moon is essentially a very big rock"]
    }
    ```

The text and its width are hot-reloaded from the json file. You can also move and scale the text with the mouse, because we loaded it with a [(persistent) anchor](../placement/persistant_placement).

<video src="../static/tuto2.mp4" muted autoplay loop controls width="100%" >
</video>

## Animations and screen space tracking

We can add a point that follows a simple trajectory:
```cpp 
    auto moon = Point::Add([] (TimeObject t) -> vec {
        float angle = t.inner_time;
        scalar r = 1.3;
        return r*vec(cos(angle), sin(angle), 0);
    });
    show << moon;
``` 
And a text label that follows the point:
```cpp 
    show << Latex::Add("The moon")->track([moon] () {return moon->getCurrentPos();}, vec2(0,-0.05));
```

## Polyscope quantities

A scalar field can appear at a different moment than its mesh, and you can change its own polyscope settings:

```cpp
    Vec tide = Vec::Zero(planet->getVertices().size());
    auto q = planet->pc->addVertexScalarQuantity("tide",tide);
    auto tide_plot = AddPolyscopeQuantity(q);
    tide_plot->q->setColorMap("blues");
```

A simple but powerful idea is to update the scalar values and the mesh in the same updater:

```cpp
    auto verts = planet->getVertices();

    tide_plot->updater = [verts,planet,q,tide,moon](TimeObject t){
        Vec values = tide;
        vec m = moon->getCurrentPos();
        auto new_pos = verts;
        for (size_t i = 0; i < planet->getVertices().size(); i++) {
            values(i) = 1/(verts[i] - m).squaredNorm();
            new_pos[i] += 0.01*values(i)*verts[i];// offset sphere in normal direction
        }
        q->updateData(values);
        q->setMapRange({values.minCoeff(),values.maxCoeff()}); //required for polyscope to update
        planet->updateMesh(new_pos);
    };

    show << tide_plot;
```

<video src="../static/tuto3.mp4" muted autoplay loop controls width="100%" >
</video>

Pretty simple, right?

# Full code

```cpp
#include "slope.h"

using namespace slope;
Slideshow show;


void init () {
    Latex::UsePackage("libertine"); // set font
    LatexLoader::Init("text.json"); // set latex source

    show << Title("The moon and the tides")->at(CENTER);
    show << inNextFrame << TOP;

    auto planet = Mesh::Add("sphere.obj");
    show << planet;
    planet->pc->setSurfaceColor(glm::vec3(0.5,0.6,1));


    show << CameraView::Add("view1");

    show << LatexLoader::LoadWithAnchor("moon1");


    show << inNextFrame;

    auto moon = Point::Add([] (TimeObject t) -> vec {
        float angle = t.inner_time;
        scalar r = 1.3;
        return r*vec(cos(angle), sin(angle), 0);
    });

    show << moon;
    show << Latex::Add("The moon")->track([moon] () {return moon->getCurrentPos();}, vec2(0,-0.05));

    Vec tide = Vec::Zero(planet->getVertices().size());
    auto q = planet->pc->addVertexScalarQuantity("tide",tide);
    auto tide_plot = AddPolyscopeQuantity(q);

    auto verts = planet->getVertices();
    tide_plot->q->setColorMap("blues");

    tide_plot->updater = [verts,planet,q,tide,moon](TimeObject t){
        Vec values = tide;
        vec m = moon->getCurrentPos();
        auto new_pos = verts;
        for (size_t i = 0; i < planet->getVertices().size(); i++) {
            values(i) = 1/(verts[i] - m).squaredNorm();
            new_pos[i] += 0.01*values(i)*verts[i];// offset sphere in normal direction
        }
        q->updateData(values);
        q->setMapRange({values.minCoeff(),values.maxCoeff()}); // required for polyscope to update
        planet->updateMesh(new_pos);
    };

    show << tide_plot;

    show << newFrame;
    // make more slides here!
}

int main(int argc,char** argv) {
    show.init("A simple project",argc,argv);
    init();
    show.run();
    return 0;
}

```
