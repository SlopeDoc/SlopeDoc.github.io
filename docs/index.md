---
title: What is Slope?
---


Exporting scientific results or complicated concepts into pretty presentations is a very hard process that very often leads to a sad succession of screenshots and equations.


But talking about graphics and geometry without 3D is both a waste of joy and clarity.

Hence we propose **Slope**, a 3D slide engine built on top of [Polyscope](https://polyscope.run/), which can be loaded on top of your scientific code!

The goal is to allow researchers, teachers and geometry lovers to easily illustrate concepts with *pretty & interactive* 3D slides and animations.


=== "Live slides"

    <iframe src="static/web/front.html" title="Slope live slides" allowfullscreen
            style="width: 100%; aspect-ratio: 16/9; border: 0; display: block"></iframe>

=== "Video"

    <video src="static/front.mp4" poster="static/front.jpg" preload="none" muted loop controls
           style="width: 100%; aspect-ratio: 16/9; display: block"></video>

### Main features:

- :fire: **WEB EXPORT** :fire: look at [this](https://baptiste-genest.github.io/slides/bsp-ot.html)
- :fire: **Python bindings** :fire: `pip install slope-slides`, and even the animations are hot-reloaded, see [the Python page](deck/python.md)
- Easy integration of all polyscope primitives and quantities
- LaTeX compilation, with hot-reloading
- Slides composed in a hot-reloadable YAML deck, which you can edit while the show runs
- :fire: **In-App text editor & documentation!** :fire:
- :fire: **Live shaders, synchronizable with polyscope!** :fire:
- :fire: **Animation logic in hot-reloaded Lua snippets** :fire:, and values tunable live while the show runs
- Full control over objects and animations
- Automatic transitions
- [Shadows](Primitives/shadows.md) in the 3D scene
- [Several 3D views](Primitives/viewports.md) on one slide
- Step by step code display
- Plots drawn live: curves, scatters and log axes, from a file, a formula or your own data
- Interactivity with ImGui widgets
- Forced breaks to control the pace of the talk, and a rehearsal mode
- Labels that follow points of the 3D scene


### Presentations with *Slope*:

Here is a [YouTube playlist of presentations made with Slope](https://youtube.com/playlist?list=PLmC_RrzoO5-dHpV4h-ZX7077p0G-bjQWw&si=YfHUrDVlMtzPaDGn). Please let me know if you want to add your presentation to the list!

### Workflow tutorial

<div style="position: relative; width: 100%; aspect-ratio: 16 / 9;">
  <iframe src="https://www.youtube-nocookie.com/embed/YEEsuHSZFN0"
          title="Slope workflow tutorial"
          style="position: absolute; inset: 0; width: 100%; height: 100%; border: 0;"
          allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture; web-share"
          referrerpolicy="strict-origin-when-cross-origin"
          allowfullscreen></iframe>
</div>
