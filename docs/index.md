---
title: What is Slope?
---


Exporting scientific results or complicated concepts into pretty presentations is a very hard process that very often leads to a sad succession of screenshots and equations.


But talking about graphics and geometry without 3D is both a waste of joy and clarity.

Hence we propose **Slope**, a 3D slide engine built on top of [Polyscope](https://polyscope.run/), which can be loaded on top of your scientific code!

The goal is to allow researchers, teachers and geometry lovers to easily illustrate concepts with *pretty & interactive* 3D slides and animations.


<video width="100%" autoplay loop muted>
  <source src="static/slope_intro.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>

### Main features:

- :fire: **WEB EXPORT** :fire: look at [this](https://baptiste-genest.github.io/slides/bsp-ot.html)
- :fire: **Python bindings** :fire: `pip install slope-slides`, and even the animations are hot-reloaded, see [the Python page](deck/python.md)
- Easy integration of all polyscope primitives and quantities
- LaTeX compilation, with hot-reloading
- Slides can be composed in a hot-reloadable YAML deck, editable while running
- :fire: **In-App text editor & documentation!** :fire:
- :fire: **Live shaders, synchronizable with polyscope!** :fire:
- :fire: **Animation logic in hot-reloaded Lua snippets** :fire:, and values tunable live while the show runs
- Full control over objects and animations
- Automatic transitions
- Step by step code display
- Plots drawn live: curves, scatters and log axes, from a file, a formula or your own data
- Interactivity with ImGui widgets
- Possible forced breaks to control the pace of the presentation and talk rehearsal mode
- 3D world to screen tracking


### Presentations with *Slope*:

Here is a link to a youtube playlist containing presentations with Slope : [link](https://youtube.com/playlist?list=PLmC_RrzoO5-dHpV4h-ZX7077p0G-bjQWw&si=YfHUrDVlMtzPaDGn). Please let me know if you want to add your presentation to the list!

### Workflow tutorial

<div style="position: relative; width: 100%; aspect-ratio: 16 / 9;">
  <iframe src="https://www.youtube-nocookie.com/embed/YEEsuHSZFN0"
          title="Slope workflow tutorial"
          style="position: absolute; inset: 0; width: 100%; height: 100%; border: 0;"
          allow="accelerometer; autoplay; clipboard-write; encrypted-media; gyroscope; picture-in-picture; web-share"
          referrerpolicy="strict-origin-when-cross-origin"
          allowfullscreen></iframe>
</div>
