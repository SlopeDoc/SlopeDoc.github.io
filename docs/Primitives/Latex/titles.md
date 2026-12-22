---
title: Titles
---

As titles are a special kind of text, you can use the ```Title(std::string text)``` wrapper, it creates a (special) latex object that is larger by default and is *unique*: if a new title is added to a slide it will replace the previous one.
``` c++
    show << Title("This is a title");
    // add some stuff
    show << inNextFrame << Title("This is the new title"); //everything is copied but the title is replaced
    show << newFrameSameTitle;// everything is removed except the title 

```

### Table of contents

Press ```tab``` to see the list of all titles. Click on one to jump to the first slide with this title, which is useful for questions at the end of a talk!

So it is best to give each slide a title. A slide without one appears in the list as its slide number.

## Deck format

```yaml
- frame:
    - title: First slide    # replaces any previous title
      at: TOP
- frame:
    - ...
  same_title: true          # a frame key, not an item: keep the previous title
```
