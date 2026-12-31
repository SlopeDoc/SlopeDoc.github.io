---
title: Interactivity & Widgets
---

Since Slope works on top of polyscope, you keep the control over the camera with usual mouse control.

To make a presentation interactive, add ImGui widgets as primitives:
```c++
    float* f = new float(1); // make sure to allocate on heap

    show << Point::Add([f](TimeObject t) {
        scalar th = (*f)*t.inner_time;
        return vec(cos(th),sin(th),0);
    });

    show << ImGuiWidgets::Add([f]() {
        ImGui::SliderFloat("speed",f,0,10);
    },"window name");
```

!!! note "```ImGuiWidgets::Add(const std::function<void()>& callback,std::string window_name)```"

<video width="100%" autoplay loop muted>
  <source src="../../static/interactivity.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>

## Widgets, or parameters ?

Use a widget for values the audience should see you change. It needs a heap-allocated value and a callback.

For a value you only tune while preparing the talk, use a [tunable parameter](params.md). It takes one line, gives you a slider, a color picker, a list or a 3D handle in the Tuner panel, and is saved to disk. For a formula, use a [Lua snippet](snippets.md).
