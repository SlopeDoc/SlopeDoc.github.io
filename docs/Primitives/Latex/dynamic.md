---
title: Hot Reloading
---

When creating the slides, text is more often edited than the rest. In order to avoid recompiling, hot reloading of an external source file is possible.

!!! tip "Only useful in pure C++"
    If you use a [deck](../../../deck/getting_started), you don't need this file. The simplest is to write the latex directly in the yaml, with [`latex:` and `formula:`](../latex#deck-format), because the deck is already hot-reloaded.

=== "Json LaTeX source"

    ``` json
    {
    "key1":[0,"Some text"],
    "key2":[1,"\pi \approx 3",80]
    }
    ```

=== "Code"

    ``` c++
    LatexLoader::Init("latex.json");

    show << LatexLoader::Load("key1");

    // equivalent to LatexLoader::Load("key2")->at("key2")
    show << LatexLoader::LoadWithAnchor("key2");
    ```

In the json file, the first element is 0 for text or 1 for a formula. The second is the content. The third is optional, and is the width of the text before a line break, in pt.

<video width="100%" autoplay loop muted>
  <source src="../../../static/hot_reload.mp4" type="video/mp4">
  Your browser does not support the video tag.
</video>
