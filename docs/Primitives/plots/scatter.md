---
title: Scatter
---

A simple scatter plot, over a [board](../board):

```yaml title="deck.yaml"
- scatter: samples      # "board: conv" implied, the last board declared
  data: residuals.csv   # one source: data, values, points
  size: 6
  caption: measured
```

`points:` is a list of `[x, y]`, and `values:` a list of numbers over an optional `span: [min, max]`. Points outside the range are not drawn.

## Settings

| Setting | Meaning | Default |
| --- | --- | --- |
| `s/color` | color of the marks | next in the board's palette |
| `s/size` | radius of a mark, in pixels | 5 |
| `s/reveal` | how much of it is shown, 0 to 1 | 1 |

Like a curve, a scatter appears from left to right, and `caption` is its text in the
[legend](../board#the-legend). You can change these settings in the same
[three ways](../board#setting-a-value) as those of a board.

Unlike a curve, a scatter has no shader to edit.

## In C++

```c++ title="main.cpp"
deck.registerObject("points", Scatter::Add("points", "conv", "residuals.csv"));
```

??? note "```c++ Scatter::Add(name, board, ...)```"
    ```c++
    Scatter::Add("s", fig, points);            // vector<vec2>
    Scatter::Add("s", fig, "residuals.csv");   // two columns, re-read on save
    Scatter::Add("s", fig, ys, vec2(0, 10));   // values on a grid
    ```
