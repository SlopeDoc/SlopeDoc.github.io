---
title: Code and algorithms
---

## Step by step code display

If you are doing computer science, algorithms and code are very often something you want to explain.
You can put a source file on a slide, syntax highlighted, and walk through it
line by line.

<video src="../../static/code.mp4" muted autoplay loop controls width="100%" >
</video>

```c++
auto code = Code::FromFile("newton.py");
show << code->at("code") << code->reveal(START);
show << inNextFrame << code->reveal("loop") << code->focus("loop");
```

If you edit the file while the talk runs, it is reloaded on
the next frame.

### Builders

!!! note "```c++ Code::FromFile(path file);``` — the whole file, language from its extension"
!!! note "```c++ Code::FromFile(path file, int first_line, int last_line);``` — a slice, 1-based, `last_line <= 0` for "to the end""
!!! note "```c++ Code::FromFile(path file, std::string begin_marker, std::string end_marker);``` — the span between two markers, markers excluded"
!!! note "```c++ Code::Add(std::string source, CodeLanguage lang = CodeLanguage::PlainText());``` — a string written in C++"

Each builder takes an optional `CodeLanguage`, to use another language than the one of the
extension: `CodeLanguage::ForName("python")`, `ForExtension("py")`.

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

## Revealing and focusing

```c++
show << code->reveal(START);                    // nothing written yet
show << inNextFrame << code->reveal("relax");   // types up to the end of the region
show << inNextFrame << code->focus("relax");    // dims everything else
show << inNextFrame << code->reveal(END) << code->unfocus();
```

| Cue | Takes |
| --- | --- |
| `reveal(START)` / `reveal(END)` | nothing, or all of it |
| `reveal("label")` | a point, or the end of a region |
| `reveal(line)` | a line of the code, 1-based |
| `focus("region")` | a named region |
| `focus("from", "to")` | the span between two labels |
| `focus(first, last)` | a line range |
| `unfocus()` | the whole code back at full opacity |







## Style

```c++
code->style.font         = Code::LoadFont("JetBrainsMono.ttf");
code->style.line_numbers = true;
code->style.font_scale   = 2.0f;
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

Every colour is a [named parameter](../../live/params) — `code/text`,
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
An `Algorithm` shows a LaTeX `algorithmic` environment, which you can reveal and
focus like the code above.

```c++
auto algo = Algorithm::FromFile("bfs.tex");
show << algo->at("pseudocode") << algo->focus("loop");
```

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

!!! note "```c++ Algorithm::FromFile(path file, scalar scale = 1, int width = -1);``` — a `.tex` file with the environment"
!!! note "```c++ Algorithm::Add(TexObject tex, scalar scale = 1, int width = -1);``` — the same written in C++"



### Marks instead of regions

`\slopemark{name}` gives a name to its line. Use these names in `reveal` and `focus`,
[as above](#revealing-and-focusing). `focus("relax")` shows the line of
one mark, `focus("relax", "relaxed")` the lines between two marks.





## Deck format

```yaml
- code: newton.py         # the file, relative to the data path
  id: newton
  at: source              # placement, defaults to a label from the filename
  lines: [12, 40]         # a slice, 1-based
  language: python        # overrides the extension
  line_numbers: absolute  # true | false | absolute | relative
  font: JetBrainsMono.ttf
  font_scale: 2.0
  tracking: 1.0
  line_spacing: 1.15
  padding: 12
  dim: 0.35               # style.dim_factor

- step
- set: newton             # the code stays where it is
  reveal: relax           # START, END, a label, or a line number
  focus: relax            # a region, [label, label], [first, last], or null
```

Pseudocode is an `algo:` item, with the same keys:

```yaml
- algo: bfs.tex           # the file, relative to the data path
  id: bfs
  at: pseudocode          # defaults to a label from the filename
  scale: 1.0
  width: 300              # pt
  dim: 0.35

- step
- set: bfs
  focus: loop             # a mark, [from, to], [first, last], or null
  reveal: relax           # START, END, a mark, or a line number
```

If you edit the `.tex` file while the talk runs, the pseudocode is recompiled
in place.
