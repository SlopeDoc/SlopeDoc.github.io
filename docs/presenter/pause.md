---
title: Timed pauses
---

If, despite your best efforts, you tend to speak too fast during presentations, slope has the solution for you: forced breaks!

Add a pause to a slide, and when you press ``right arrow``, slope waits before going to the next slide!

```yaml title="deck.yaml"
- frame:
    - mesh: bunny.obj
    - pause: 3              # hold this slide 3 seconds before moving on
- frame:
    - title: Done!
```

## In C++

In [pure C++](../../tutorial), use `Pause::Add`:

```c++
show << Mesh::Add("bunny.obj");
show << Pause::Add(2.0); // will hold this slide for 2 seconds before moving forward
show << newFrame << Title("Done!")->at(TOP);
```
