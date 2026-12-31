---
title: Adding primitives
---

In pure C++, you show a primitive with `show <<`, as described in [Slide management](../slide). This page gives the C++ version of what the pages of the [primitives](../../Primitives/screen_primitives) do in a deck.

```c++ title="main.cpp"
#include "slope.h"
using namespace slope;

Slideshow show;

int main(int argc, char** argv) {
    show.init("video_demo", argc, argv);
    show << Video::Add("clip.mp4")->at(CENTER);
    show.run();
    return 0;
}
```

The other [screen primitives](../../Primitives/screen_primitives) work in the same way:

```c++
show << Image::Add("slope_logo.png");
show << Gif::Add("puppy_dance.gif");
show << Webcam::Add()->at(CENTER);
show << Video::Add("clip.mp4", 640);     // decoded at a smaller width
show << Latex::Add("Some text, can use math $\\pi$");
show << Formula::Add("\\int_0^1 t dt = 8"); // math mode by default
show << Shader::FromFile("plasma.frag")->at(CENTER);
```

You can write your text in the program, or [load](../../Primitives/Latex/dynamic) it from an external source (recommended).

## Titles

``` c++
show << Title("This is a title");
// add some stuff
show << inNextFrame << Title("This is the new title"); // everything is copied but the title is replaced
show << newFrameSameTitle; // everything is removed except the title
```

## Placement

The simplest way to place a screen primitive in a slide is through absolute placement (expressed in relative coordinates):

``` c++
// place at half of the width and 20% of the height, from the top-left
show << Image::Add("dog.png")->at(0.5,0.2);
```

There are shortcuts for common positions:

```c++
show << Title("absolute")->at(TOP); // also exist with CENTER and BOTTOM
show << PlaceLeft(ptr,y_coord,offset);
show << PlaceRight(ptr,y_coord,offset);
show << PlaceBottom(ptr,x_coord,offset);
show << PlaceTop(ptr,x_coord,offset);
```

With a [label](../../placement/placement), you can move the primitive with the mouse:

```c++
show << slope_logo->at("label1");
show << inNextFrame << slope_logo->at("label2"); // will move from label1 pos to label2 pos
```

### Relative placement

Primitives can be placed with respect to another one. If the reference primitive moves, the other one follows:

``` c++
show << Latex::Add("I'm A")->at("A");
show << PlaceBelow(Latex::Add("I follow A"),0.03);
```

If you don't give ```other```, the reference is the *last* screen primitive added to the slide:

```c++
show << Title("Relative is better")->at(TOP);
show << PlaceBelow(Latex::Add("sub title"),0.1); // will place below title
```

??? note "Shortcuts for the most common cases"
    ```c++
    PlaceNextTo(ScreenPrimitivePtr ptr,int side,scalar paddingx = 0.01,ScreenPrimitivePtr other = nullptr) // side 0 = left, side 1 = right
    PlaceBelow(ScreenPrimitivePtr ptr,ScreenPrimitivePtr other,scalar paddingy = 0.01)
    PlaceBelow(ScreenPrimitivePtr ptr,scalar paddingy = 0.01) // relative to the last primitive inserted
    PlaceAbove(ScreenPrimitivePtr ptr,ScreenPrimitivePtr other,scalar paddingy = 0.01)
    ```

??? note "```PlaceRelative(ScreenPrimitivePtr A,ScreenPrimitivePtr other,placeX X,placeY Y,scalar paddingX,scalar paddingY)```"
    - ```ScreenPrimitivePtr A``` primitive to place
    - ```ScreenPrimitivePtr other``` the reference primitive
    - ```placeX X``` can be:  ```REL_LEFT, ABS_LEFT, CENTER_X,SAME_X,REL_RIGHT,ABS_RIGHT``` for example ```REL_LEFT``` will place A to the left of B, ```ABS_RIGHT``` will place A to the right of the screen
    - ```placeY Y``` can be:  ```REL_TOP, ABS_TOP, CENTER_Y,SAME_Y,REL_BOTTOM,ABS_BOTTOM```
    - ```scalar paddingX ``` horizontal gap, away from the side given by placeX
    - ```scalar paddingY ``` vertical gap, away from the side given by placeY

### Tracking

To make a 2D object, for instance a label, [follow](../../placement/tracking) a 3D object, use the ```track``` method:

```c++
show << particle;
show << Formula::Add("x")->track([particle] () {return particle->getCurrentPos();}, vec2(0.03,0.03));
```

For a fixed point of the 3D scene, use `at(pos, offset)`. For a point of a shader, use `tracker`:

```c++
fx->setView(vec2(0, 0), 3.2);                   // 3.2 world units above the middle
show << eq->at(fx->tracker(vec2(1, 0)));        // sits on the point z = 1
show << lbl->at(fx->tracker([]{ return Snippet::get("center").v2(); }, vec2(0.025, -0.03)));
```

If the view itself moves (`bindView`), the label follows.

??? note "```track(const std::function<vec()>& placer,vec2 offset)```"
    - ```const std::function<vec()>& placer``` a function that returns the 3D position to follow. Usually a lambda that captures the object to follow, see the example.
    - ```vec2 offset``` shift on the screen from that point, as a fraction of the screen size (```vec2(0.1,0.2)``` shifts by 10% of the screen width and 20% of the screen height)

??? note "Other ways to follow a point"
    ```c++
    at(const vec& pos, vec2 offset)
    tracker(const vec2& world, vec2 offset) // also taking a std::function<vec2()>
    ```

### World planes

`onPlane` puts a screen primitive [in the 3D scene](../../placement/world_planes):

```c++
show << Formula::Add("\\mathbf{n}")->onPlane("wall");
show << fig->onPlane(vec(0,0,0), vec(0.6,0,0), vec(0,0,1));
```

??? note "```onPlane(const vec& origin,const vec& u,const vec& normal,scalar alpha = 1)```"
    The width of the item is the length of ```u```. Its proportions are kept.

## Arrows and boxes

```Arrow2D``` connects two things, and ```Box2D``` draws a rectangle around other screen primitives, with some `padding`:

```c++
show << Arrow2D::Add(Arrow2D::Attach(formula),        // a screen primitive
                     Arrow2D::AttachLabel("target")); // a persistent label

auto box = Box2D::Add(theorem, formula);
box->style.filled = true;   // filled with the background color by default,
                            // or box->setFillColor(...)
show << box;
```

An endpoint is a fixed position, a label, or a screen primitive. Each endpoint also has an `offset`, to adjust where the arrow starts and ends.

| Field | Effect |
| --- | --- |
| `bend` | how much the arrow curves, as a fraction of its length |
| `head` | arrowhead size, relative units |
| `margin` | gap kept between an endpoint and its target |
| `from.offset` / `to.offset` | shift of the attach points |

Like any primitive, the box is drawn in the order you add it to the slide. Add it *before* its targets to draw it behind them, *after* to cover them.

## Code and plots

```c++
auto code = Code::FromFile("newton.py");
show << code->at("code") << code->reveal(START);        // nothing written yet
show << inNextFrame << code->reveal("relax");           // types up to the end of the region
show << inNextFrame << code->focus("relax");            // dims everything else
show << inNextFrame << code->reveal(END) << code->unfocus();

auto algo = Algorithm::FromFile("bfs.tex");
show << algo->at("pseudocode") << algo->focus("loop");
```

```c++
show << Board::Add("fig", vec2(-M_PI, M_PI), vec2(-1.2, 1.2))->at("figure")
     << inNextFrame
     << Plot::Add("sine", "fig", [](scalar x){ return std::sin(x); })
     << Scatter::Add("points", "fig", "residuals.csv")
     << Legend::Add("fig");
```

Use `label(primitive, at)` to attach a text to a point of the board, given in data coordinates:

```c++
show << fig->label(Formula::Add("\\varepsilon_{20}"), vec2(20, 1e-4), vec2(-0.03, 0));
```

??? note "```c++ Board::label(ScreenPrimitivePtr p, vec2 at, vec2 offset = vec2::Zero());```"
    `at` is in data units, on a log axis too. `offset` then shifts the
    label in screen units, so that it does not hide the point.

## 3D objects

To give an object a different transform on each slide, use the ```at``` method:

``` c++
show << M->at("bunny"); // a label, to move it with the gizmos
show << inNextFrame << M->at(vec(1,1,1)); // same as at(Transform::Translation(x));
show << inNextFrame << M->at(vec(-1,-1,-1)); // will transition between transforms
```

A [quantity](../../Primitives/quantities) is its own primitive:

```c++
auto field = AddPolyscopeQuantity(q);
// displays mesh first, then the scalar field
show << mesh << inNextFrame << field;
```

### Camera

Load a [view](../../Primitives/camera) saved with ```C```:

```c++
show << CameraView::Add("side_view");
```

### Viewports

```c++
auto left = Viewport::Add("left");
show << In(left, bunny->at("bunny_spot"));
show << In({Viewport::Main(), left}, dragon);
show << In(left, CameraView::Add("side", true));
show << Viewport::Main()->at("scene_left");
```

### Shadows

```c++
show << Sun::Add("morning");                  // edited in the Tuner
show << Sun{.from = vec(-1, 0, 1), .fly = 2}; // a fixed direction
show << Sun{.off = true, .only_here = true};  // no shadows on this slide
show << NoShadow(mesh->at("spot"));           // this object casts no shadow
```

## Background

```c++
show << Background("bg");             // a named color, tuned live
show << Background(0.1, 0.1, 0.12);   // or a literal
```

## Updaters and keyframes

An [updater](../../Primitives/Animation) can test the number of slides since the primitive appeared:

```c++
pc->updater = [pc] (TimeObject t) {
    if (t.relative_frame_number == 0) {
        // do something
    } else if (t.relative_frame_number == 1) {
        // do something else
    }
};
```

If you insert a slide, all these frame numbers become wrong. To avoid them, you can replace the updater or use keyframes.

You can replace the updater from a given slide on, so that you write each behavior where it starts:

```c++
auto pc = PointCloud::Add(positions);
pc->updater = [pc] (TimeObject t) {
    // default behavior
};
show << inNextFrame << pc;
// do stuff, create new slides, etc...
show << pc->setUpdater([pc] (TimeObject time){
    // new behavior starting from this frame
});
```

To name a frame, use a keyframe, then test it with `t.afterKeyframe("noise_on")`:

```c++
show << Keyframe("noise_on");
```
