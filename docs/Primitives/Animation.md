---
title: Animation
---

For simple animations, you can stay entirely in the deck. For more complex ones, write them in C++/Python, see at the end of this page.

To make something move, write its motion in a [snippet](../../live/snippets) and use its name in the deck. It is reloaded when you save:

```lua title="snippets.lua"
--- orbit
return vec3(math.cos(t.from_begin), math.sin(t.from_begin), 0)
```

```yaml title="deck.yaml"
- mesh: bunny.obj
  transform: {pos: orbit}
```

Here `t` gives the time, the current slide and the keyframes described below.

??? note "What `t` contains"
    `t` is called a `TimeObject` in C++/Python. It contains:

    - ```from_begin``` (s) : time from start of the program
    - ```from_action``` (s) : time from last slide change
    - ```inner_time``` (s) : time from first appearance on screen
    - ```absolute_frame_number``` (int) : current frame number from first slide
    - ```relative_frame_number``` (int) : number of slides from first appearance of this primitive
    - ```transition_parameter``` : 0 to 1 across *this primitive's* own intro or outro
    - ```slide_progress``` : 0 to 1 across the whole slide change, the same for every primitive

    [Shaders](../Shader/basics#following-the-talk) (as uniforms) and [snippets](../../live/snippets#built-ins) can read these fields too, under the same names. Only `inner_time` and `relative_frame_number` do not exist in snippets.

## Keyframes

To start an animation on a given slide, give a name to this slide in the deck, and use this name in the animation. It still works when you add or move slides:

```yaml title="deck.yaml"
- object: cloud
- step
- keyframe: noise_on
```

- ```t.afterKeyframe("label")``` : true from the labeled frame on
- ```t.atKeyframe("label")``` : true exactly on the labeled frame
- ```t.beforeKeyframe("label")``` : true strictly before it

If no slide has this name, they return false and you get a warning in the terminal.

### Counting from a keyframe

For a smooth change, or one in several stages, two functions measure how far you are from a keyframe:

=== "C++"

    ```c++
    int stage = std::clamp(t.slidesSinceKeyframe("build"), 0, 3);   // in slides
    scalar a  = smoothstep(t.secondsSinceKeyframe("wobble") / 0.8); // in seconds
    ```

=== "Python"

    ```python
    stage = np.clip(t.slidesSinceKeyframe("build"), 0, 3)      # in slides
    a = np.clip(t.secondsSinceKeyframe("wobble") / 0.8, 0, 1)  # in seconds
    a = a * a * (3 - 2 * a)                                    # smoothstep
    ```

- ```t.slidesSinceKeyframe("label")``` : number of slides since the keyframe, 0 on it and negative before.
- ```t.secondsSinceKeyframe("label")``` : seconds since that keyframe was **reached**, and 0 before. Unlike `from_action`, it is not set back to 0 at every slide.

### Moving between two states

```duringKeyframe``` goes from 0 to 1 when you arrive on its keyframe, and back to 0 when you leave it. Use it as a weight to go smoothly from one state to another:

```c++
pos = rest * t.duringKeyframe("a") + moved * t.duringKeyframe("b");
```

To keep the weight at 1 over several slides, give the first and the last keyframe, `t.duringKeyframe("from", "to")`.

`sinceKeyframe` also goes from 0 to 1, but stays at 1 afterwards. Use it for a value that should keep its new state after the keyframe:

```c++
alpha = t.sinceKeyframe("reveal");
```

??? note "More on the weights"
    - The weights of two neighbouring keyframes always add up to 1. The weight of an unknown name is 0.
    - If you write each state as an *offset* from a resting value, you don't need a weight for the resting state.
    - Both functions take a last argument `sequential`. With it, one weight goes back to 0 before the next one starts to rise, so two states are never mixed.
    - `slidesSinceKeyframe` returns a large negative value for an unknown name, so tests like `>= n` are false.

All these functions have the same names in Python and in snippets. For example, to move an object up at the keyframe `up`:

```lua title="snippets.lua"
--- height
return vec3(0, 0, 0.5 * t.sinceKeyframe("up"))
```

```yaml title="deck.yaml"
- mesh: bunny.obj
  transform: {pos: height}
- step
- keyframe: up
```

In a shader, leave out the `t.` and write `sinceKeyframe("up")`.

## Complex animations in C++/Python

For complex animations, you might want to control each part of an object at each frame. To do so, every primitive has an updater, a function called at each frame that can change the primitive over time. It receives `t` as an argument. In [Python](../../deck/python#animation), the updater is reloaded when you save the script. In C++, you have to rebuild after each edit, so to avoid this, put its constants in [parameters](../../live/params), and often the motion itself in a [snippet](../../live/snippets). Both are reloaded when you save.

=== "C++"

    ```c++ title="main.cpp"
    auto pc = PointCloud::Add(positions);
    pc->updater = [pc, positions] (TimeObject t) {
        if (t.afterKeyframe("noise_on")) {
            auto P = positions;
            for (auto& x : P)
                x(0) += std::sin(t.inner_time);
            pc->updateCloud(P);
        }
    };
    deck.registerObject("cloud", pc);
    ```

=== "Python"

    ```python title="talk.py"
    pc = slope.PointCloud.Add(positions)

    def add_noise(t):
        if t.afterKeyframe("noise_on"):
            P = positions.copy()
            P[:, 0] += np.sin(t.inner_time)
            pc.updateCloud(P)

    pc.updater = add_noise
    deck.registerObject("cloud", pc)
    ```

You can also test `t.relative_frame_number`, but if you insert a slide, all these frame numbers become wrong. In pure C++, you can also [replace the updater](../../workflow/primitives#updaters-and-keyframes) from a given slide on.
