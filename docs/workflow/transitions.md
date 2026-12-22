---
title: Automatic transitions
---

Slope handles automatically fade in/fade out, and primitive displacement between slides.

A primitive is one object, and it can be placed on several slides.

If a primitive is at one position on a slide, and at another position on the next slide, slope animates the move between the two:

```c++
    auto text = Title("follow me");
    show << text->at(TOP);
    show << inNextFrame << text->at(BOTTOM); // text will slide from top to bot

```
Here ```inNextFrame``` keeps the title on the next slide. When you add it again, the new position replaces the old one.


<video width="100%" autoplay loop muted>
  <source src="../../static/transition.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>

