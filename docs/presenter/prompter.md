---
title: Speaker notes
---

Slope can open a **second window** acting as a teleprompter that shows your notes for the slides currently on screen. Keep it on your laptop while the presentation is projected on the main screen.

## Writing a script

Write your notes in a plain text file. A line like ``[tag]`` starts a note, which goes on until the next tag:

```title="notes.txt"
[intro]
Welcome everyone. Today we talk about bunnies.
Take it slow here.

[results]
Insist on the convergence plot.
```

## Linking notes to slides

In C++, give the file to the show once, then put the slides that share a note between a tag and ``ClosePromptTag``:

```c++
    show.setScriptFile("notes.txt"); // path relative to the project folder

    show << promptTag("intro");
    show << Title("Welcome")->at(CENTER);
    show << newFrame; /* ... */
    show << promptTag("results");
    show << newFrame; /* ... */
```

The notes window always shows the note of the current slide.
