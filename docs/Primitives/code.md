---
title: Code and algorithms
---

If you are doing computer science, algorithms and code are very often something you want to explain.
You can put a source file on a slide, syntax highlighted, and walk through it
line by line.

<video src="../../static/code.mp4" muted autoplay loop controls width="100%" >
</video>

```yaml title="deck.yaml"
- code: newton.py
  id: newton
  at: source
  reveal: START           # nothing written yet
- step
- set: newton             # the code stays where it is
  reveal: relax           # START, END, a label, or a line number
  focus: relax            # a region, [label, label], [first, last], or null
```

If you edit the file while the talk runs, it is reloaded on
the next frame.

## Named regions

To avoid counting lines, you can add marks in the source file:

```python
# slope:begin relax
for v in verts:
    v.p += step * force(v)
# slope:end relax
# slope:here done
```

`slope:begin` / `slope:end` give a name to a **region**, and `slope:here` to a **point**. The
lines with these marks are not shown on the slide.


## Style

```yaml title="deck.yaml"
- code: newton.py         # the file, relative to the data path
  id: newton
  at: source              # a label, by default the name of the file
  lines: [12, 40]         # a slice, 1-based
  language: python        # overrides the extension
  line_numbers: absolute  # true | false | absolute | relative
  font: JetBrainsMono.ttf
  font_scale: 2.0
  tracking: 1.0
  line_spacing: 1.15
  padding: 12
  dim: 0.35               # style.dim_factor
```

Every color is a [named parameter](../../live/params), like `code/text`,
`code/keyword`, `code/type`, `code/comment`, `code/literal`, `code/preproc`,
`code/function`, `code/constant`, `code/variable`, `code/operator`,
`code/line_number`, `code/highlight`, `code/background`. To share a style, set a field of `style` to a `Color` you have already defined.

## Languages

Highlighting comes from [tree-sitter](https://tree-sitter.github.io/).
**python, glsl, cpp and yaml** are built by default. A deck is yaml, so slope
can show its own decks. To change or add a language, set the cmake
variables, see [build](../../cmake#code-syntax-highlighting).

A file with an unknown extension is drawn as plain text.

## Pseudocode

To explain an algorithm, you often want pseudocode instead of source code.
An `algo:` item shows a LaTeX `algorithmic` environment, which you can reveal and
focus like the code above, with the same keys. Load the latex package first, with `preamble: \usepackage{algpseudocode}` at the top of the deck.

```latex
\begin{algorithmic}
\Procedure{BFS}{$G, s$}
  \State $Q \gets \{s\}$
  \While{$Q \neq \emptyset$} \slopemark{loop}
    \State $u \gets \Call{Pop}{Q}$ \Comment{oldest first}
    \For{$v \in N(u) \setminus \mathrm{seen}$} \slopemark{relax}
      \State \Call{Push}{$Q, v$}
    \EndFor \slopemark{relaxed}
  \EndWhile
\EndProcedure
\end{algorithmic}
```

```yaml title="deck.yaml"
- algo: bfs.tex           # the file, relative to the data path
  id: bfs
  at: pseudocode          # a label, by default the name of the file
  scale: 1.0
  width: 300              # pt
  dim: 0.35
- step
- set: bfs
  focus: loop             # a mark, [from, to], [first, last], or null
  reveal: relax           # START, END, a mark, or a line number
```

`\slopemark{name}` gives a name to its line. Use these names in `reveal` and `focus`. `focus("relax")` shows the line of
one mark, `focus("relax", "relaxed")` the lines between two marks.

If you edit the `.tex` file while the talk runs, the pseudocode is recompiled
in place.

## In C++

```c++ title="main.cpp"
auto code = Code::FromFile("newton.py");
code->style.font         = Code::LoadFont("JetBrainsMono.ttf");
code->style.line_numbers = true;
code->style.font_scale   = 2.0f;
deck.registerObject("newton", code);
```

| Field | |
| --- | --- |
| `font` | any ttf file. By default `Options::CodeFont` if it is set, otherwise the monospace font of polyscope |
| `font_scale` | font size, multiplied by the scale of the item on the slide (default 2.2) |
| `tracking` | space between letters, 1 keeps the spacing of the font |
| `line_spacing` | 1.15 |
| `padding` | pixels around the block |
| `line_numbers` | off by default |
| `absolute_line_numbers` | for a slice, show the line numbers of the file. `reveal` and `focus` still count from the start of the slice |
| `dim_factor` | how far the lines outside a focus are dimmed, 1 keeps them opaque |

In [pure C++](../../workflow/primitives#code-and-plots), `reveal` and `focus` are functions of the code or of the algorithm:

| In C++ | Takes |
| --- | --- |
| `reveal(START)` / `reveal(END)` | nothing, or all of it |
| `reveal("label")` | a point, or the end of a region |
| `reveal(line)` | a line of the code, 1-based |
| `focus("region")` | a named region |
| `focus("from", "to")` | the span between two labels |
| `focus(first, last)` | a line range |
| `unfocus()` | the whole code back at full opacity |

??? note "Builders of `Code` and `Algorithm`"
    ```c++
    Code::FromFile(path file) // the whole file, language from its extension
    Code::FromFile(path file, int first_line, int last_line) // a slice, 1-based, last_line <= 0 for "to the end"
    Code::FromFile(path file, std::string begin_marker, std::string end_marker) // the span between two markers, markers excluded
    Code::Add(std::string source, CodeLanguage lang = CodeLanguage::PlainText()) // a string written in C++
    Algorithm::FromFile(path file, scalar scale = 1, int width = -1) // a .tex file with the environment
    Algorithm::Add(TexObject tex, scalar scale = 1, int width = -1) // the same written in C++
    ```

    Each builder of `Code` takes an optional `CodeLanguage`, to use another language than the one of the
    extension: `CodeLanguage::ForName("python")`, `ForExtension("py")`.
