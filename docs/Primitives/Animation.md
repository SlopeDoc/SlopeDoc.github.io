The way animations can be programmatically conceived is through updaters.

Every primitive has an updater, a function called at each frame that can change the primitive over time. It receives a `TimeObject`, which gives the time, the current slide and the keyframes described below.

An updater is written in C++, so you have to rebuild after each edit. To avoid this, put its constants in [parameters](../../live/params), and often the motion itself in a [snippet](../../live/snippets). Both are reloaded when you save.

```cpp
auto pc = PointCloud::Add(positions);
pc->updater = [pc] (TimeObject t) {

    if (t.relative_frame_number == 0) {
        auto P = pc->getPoints();
        for (auto& x : P) 
            x(0) += std::sin(t.inner_time);
        pc->updateCloud(P);
    } else if (t.relative_frame_number == 1) {
        // do something else
    }
};
```

If you insert a slide, all these frame numbers become wrong. To avoid them, you can replace the updater or use keyframes.

You can replace the updater from a given slide on, so that you write each behavior where it starts:

```cpp
auto pc = PointCloud::Add(positions);
pc->updater = [pc] (TimeObject t) {
    // default behavior
};
show << inNextFrame << pc;
// do stuff, create new slides, etc...
show << pc->setUpdater([pc] (TimeObject time){
    // new behavior starting from this frame
});
```


!!! note "```TimeObject```"
    The TimeObject given to the updater contains:

    - ```from_begin``` (s) : time from start of the program
    - ```from_action``` (s) : time from last slide change
    - ```inner_time``` (s) : time from first appearance on screen
    - ```absolute_frame_number``` (int) : current frame number from first slide
    - ```relative_frame_number``` (int) : number of slides from first appearance of this primitive
    - ```transition_parameter``` : 0 to 1 across *this primitive's* own intro or outro
    - ```slide_progress``` : 0 to 1 across the whole slide change, the same for every primitive

    [Shaders](../Shader/basics#following-the-talk) (as uniforms) and [snippets](../../live/snippets#built-ins) can read these fields too, under the same names.

## Keyframes

Code that tests frame numbers breaks when you insert or reorder slides. Instead, name the frame while composing the show, and test that name:

```cpp
show << Keyframe("noise_on");
```

```cpp
pc->updater = [pc] (TimeObject t) {
    if (t.afterKeyframe("noise_on")) {
        // ...
    }
};
```

- ```t.afterKeyframe("label")``` : true from the labeled frame on
- ```t.atKeyframe("label")``` : true exactly on the labeled frame
- ```t.beforeKeyframe("label")``` : true strictly before it

For an unknown label, they return false and print one warning in the terminal. In a [deck](../../deck/deck_format), write `- keyframe: label`.

### Counting from a keyframe

The tests above are only true or false, so they cannot make a smooth change. Two functions measure how far you are from a keyframe:

```cpp
int stage = std::clamp(t.slidesSinceKeyframe("build"), 0, 3);   // in slides
scalar a  = smoothstep(t.secondsSinceKeyframe("wobble") / 0.8); // in seconds
```

- ```t.slidesSinceKeyframe("label")``` : negative before the keyframe, 0 on it. For an unknown label, it returns a large negative value, so tests like `>= n` are false.
- ```t.secondsSinceKeyframe("label")``` : seconds since that keyframe was **reached**, and 0 before. Use it for smooth changes rather than `from_action`, which restarts at every slide change and would restart your animation too.

### Blending states helper

```duringKeyframe``` is a weight between 0 and 1. It goes from 0 to 1 during the transition **into** its keyframe, stays at 1 on it, and goes back to 0 during the transition **out** of it. The weights of two neighbouring keyframes always add up to 1, so you can mix two states like this:

```cpp
pos = rest * t.duringKeyframe("a") + moved * t.duringKeyframe("b");
```

With one name, the weight is 1 on a single slide. With `t.duringKeyframe("from", "to")`, it is 1 from `from` to `to`. The weight of an unknown name is 0. If you write each state as an *offset* from a resting value, you don't need a weight for the resting state.

`sinceKeyframe` goes up in the same way but never comes back down. Use it for a value that should keep its new state after the keyframe:

```cpp
alpha = t.sinceKeyframe("reveal");
```

Both take a last argument `sequential`. With it, one weight goes back to 0 before the next one starts to rise, so two states are never mixed.

In a snippet, you also write `t.duringKeyframe("a")`. In a shader, leave out the `t.` and write `duringKeyframe("a")`.
