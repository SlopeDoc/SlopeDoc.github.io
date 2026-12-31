---
title: Basics
---

Slides without text or equations are rare. You can write both in latex, directly in the deck:

```yaml title="deck.yaml"
- latex: \emph{inline} latex   # text mode, can use math $\pi$
  scale: 1.2                   # size multiplier (default: 1)
  width: 300                   # wrapping width in pt, where lines break
- formula: e^{i\pi}+1=0        # math mode
  at: my_label                 # a label, to drag it with the mouse
```

The compiled latex is stored in a cache, so each text is compiled only once.

Slope converts latex to png images, so very large text can look blurry. To avoid this, increase the resolution (DPI) of the images with ```slope::Options::PDFtoPNGDensity```.

To import a latex package or define your own commands, use `preamble:` or `commands:`, see the [deck settings](../../../deck/settings).

## In C++

There are two builders, one for text and one for formulas:

```c++ title="main.cpp"
deck.registerObject("text", Latex::Add("Some text, can use math $\\pi$"));
deck.registerObject("integral", Formula::Add("\\int_0^1 t dt = 8")); // math mode by default
```

To import a latex package:

```c++ title="main.cpp"
Latex::AddToPrefix("\\usepackage{libertine}");
// will be added before ALL latex objects
```

??? tip "Full string escape"
    Escaping each \ in a long string is painful. Remember that C++ has raw strings:
    ```c++
    Latex::Add(R"( much easier like that : $\pi = \int_0^3 1 dt$ )")
    ```
