---
title: Slide management 
---

You can create slides in full C++.

A presentation has exactly one ```Slideshow``` object. You add elements to its slides with ```<<```.

### Adding elements

To add an element to the current slide:
``` c++
    Slideshow show;
    show << Mesh::Add("bunny.obj");
```

### Sequencing

To make elements appear one after the other, use ```inNextFrame```:

``` c++
    show << Mesh::Add("bunny.obj");
    show << inNextFrame << Latex::Add("A bunny")->at("bunny"); // will appear in the next slide
```

To remove an object in the next slide, use ```>>```:
``` c++
    auto bunny = Mesh::Add("bunny.obj");
    show << Title("The bunny disappears!")->at(TOP) << bunny;
    show << inNextFrame >> bunny; // Title remains but bunny fades away ;-(
```


### New slide

To start a new, empty slide, use ```newFrame```:

``` c++
    show << Title("My first slide")->at(CENTER);  
    show << PointCloud::Add(X);
    show << newFrame << Title("My second slide")->at(TOP); // new slide only contains new title
```
