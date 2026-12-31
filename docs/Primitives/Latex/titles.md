---
title: Titles
---

Titles are a special kind of text, larger by default and *unique*. If you add a new title to a slide, it replaces the previous one:

```yaml title="deck.yaml"
- frame:
    - title: First slide    # replaces any previous title
      at: TOP
- frame:
    - ...
  same_title: true          # a frame key, not an item: keep the previous title
```

## Table of contents

Press ```tab``` to see the list of all titles. Click on one to jump to the first slide with this title, which is useful for questions at the end of a talk!

So it is best to give each slide a title. A slide without one appears in the list as its slide number.

## In C++

The ```Title(std::string text)``` wrapper creates this (special) latex object, see [titles in pure C++](../../../workflow/primitives#titles).
