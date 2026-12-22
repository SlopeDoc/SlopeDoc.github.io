---
title: Basics
---

In order to add text on your slides, you can add Latex, either by hardcoding it in the program, or by [loading](../dynamic) it from an external source (recommended if in pure c++, else write in the deck directly).

There are two builders, one for text and one for formulas:

```c++
    show << Latex::Add("Some text, can use math $\\pi$");
    show << Formula::Add("\\int_0^1 t dt = 8"); // math mode by default
```

To import a latex package:

```c++
    Latex::AddToPrefix("\\usepackage{libertine}"); 
    // will be added before ALL latex objects
```

The compiled latex is stored in a cache, so each text is compiled only once.

!!! tip "Full string escape"
    Escaping each \ in a long string is painful. Remember that C++ has raw strings:
    ```c++
    Latex::Add(R"( much easier like that : $\pi = \int_0^3 1 dt$ )")    
    ```

!!! note "Image resolution"
    Slope converts latex to png images, so very large text can look blurry. To avoid this, increase the resolution (DPI) of the images with ```slope::Options::PDFtoPNGDensity```.



## Deck format

Two keys create latex, one for text and one for math:

```yaml
- latex: \emph{inline} latex   # text mode, written here
  scale: 1.2                   # size multiplier (default: 1)
  width: 300                   # wrapping width in pt, where lines break
- formula: e^{i\pi}+1=0        # math mode, written here
  at: my_label                 # a label, to drag it with the mouse
```

