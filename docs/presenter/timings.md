---
title: Rehearsal timings
---

Slope can time your rehearsal so you can check the length of your talk. Launch it with ``--rehearse``:

```
./project_exe --project_path /home/.../slope_project --rehearse
```

Without this flag, nothing is timed.

Time is counted **per section**. A section is a series of consecutive slides with the same title. Press ``Tab`` to open the slide menu and see the time spent in each section, and the total.

Press ``R`` at any time to reset all timings, and ``M`` to pause/resume the timer, for instance when you take a break.

Once you have saved a run, the ``Tab`` menu shows its timings next to those of the current run, with the difference between the two. You can see at any time if you are ahead or behind.

To save the timings of a run, pick "Save and quit" when you quit. They are written to ``views/timings.json``. If you quit in any other way, the timings of the previous run are kept.
