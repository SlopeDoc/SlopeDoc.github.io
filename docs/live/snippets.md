---
title: Lua snippets
---

<video src="../../static/live_snippets.mp4" muted autoplay loop playsinline width="100%"></video>

Suppose that you want to plot a scalar field, but what should it look like? $\sin(xyz)$? $\cos(x)\cos(y)\cos(z)$? I don't know! But if you have to recompile at each guess, that's where crafting slides takes long. So instead, use snippets!

Snippets also define variables and functions that you can use everywhere, so polyscope, shaders and even latex placement stay in sync.

You can write them all in one `snippets.lua` file (or in several):

```lua title="snippets.lua"
--- envelope                      -- a value : one variable, named after the section
return math.sin(t.from_begin)

--- motion                        -- a table : one variable per key, flat
local swing = 0.5 * math.sin(t.from_begin)
return { center = vec2(swing, 0), radius = 0.5 + 0.1 * swing }

--- displace                        -- a function : a callable snippet
return function(x, y, z)
  local a = math.sin(x * 6 + t.from_begin) * math.cos(y * 6)
  return x, y, z + 0.15 * a
end

```

Then load it in the deck:

```yaml title="deck.yaml"
snippets: snippets.lua        # or a list of files
slides:
  - ...
```

Snippets are hot-reloaded while the slides run, so you can edit a formula used by an updater and see the result instantly!

You can read all these variables by name, from anywhere in your slides. [Tunable parameters](params.md) share the same names.

For instance in a shader or for the placement of an item, see [tracking](../placement/tracking.md):

```yaml title="deck.yaml"
- shader: myshader.frag
  id: fx
  view: {half: 2}       # its world space, needed to place anything on a point of it
  uniforms:
    - center            # feeds "uniform vec2 center;"
- latex: x
  follow: fx.center     # the point center, in the view of fx
```

## Built-ins

Snippets can change over time. You can read the time, the current slide and the [keyframes](../Primitives/Animation.md#keyframes) in `t`, for instance `t.from_begin` for the seconds since the start. It is the same `t` as in C++/Python, without `inner_time` and `relative_frame_number`.

You can also use Lua's `math`, `string` and `table`.

All [tunable parameters](params.md) are global variables in Lua, and you can declare new ones:

```lua title="snippets.lua"
--- envelope
local speed = param("wave/speed", 1.2, 0, 4)   -- declared here, slider in the Tuner
return math.sin(t.from_begin * speed) * amplitude   -- declared elsewhere, read by its name
```

`param()` returns the current value of the slider. If the parameter already exists, declared in C++, in Python or in another snippet, just call it by its name. Declaring it again with the same call does not change it.

??? note "```param(name, default, min, max)```"
    - ```name``` the parameter's name, `"group/name"` grouping it in the Tuner panel
    - ```default``` its value until it is edited
    - ```min```, ```max``` slider bounds, optional. If they are equal (the default), you drag the value without bounds

    Declares a [tunable parameter](params.md) on first use and returns its live value. You can only declare scalars this way. Declare a `vec2`, `vec3` or color parameter in C++/Python, then read it by its name.

## Snippet functions in shaders

You can write the values of a snippet function to a shader texture, for instance to plot a function or a heightfield.

```yaml title="deck.yaml"
- shader: field.frag
  textures:
    profile: {snippet: profile, resolution: 512, domain: [-6, 6]}
```

```glsl
uniform sampler2D profile;   // texture(profile, vec2(u, 0)).r
```

With a single number as `resolution`, the function is sampled over a segment and its argument is one number. With `[w, h]`, it is sampled over a rectangle and its argument is a `vec2`:

```yaml title="deck.yaml"
    flow: {snippet: flow, resolution: [256, 256], domain: [[-3, 3], [-3, 3]], components: 3}
```

```lua title="snippets.lua"
--- flow
return function(p) return math.exp(-p.x*p.x - p.y*p.y), -p.y, p.x end
```

If the snippet reads `t`, it is sampled again every frame. Otherwise it is sampled once, then again when the file is reloaded.

## In C++/Python

=== "C++"

    ```c++ title="main.cpp"
    static auto displace = Snippet::fn<vec(scalar,scalar,scalar)>("displace");

    mesh->updater = [mesh, V0](TimeObject) {
        vecs V = V0;
        for (size_t i = 0; i < V.size(); i++)
            V[i] = displace(V0[i](0), V0[i](1), V0[i](2)) * Snippet::get("envelope").num();
        mesh->updateMesh(V);
    };
    ```

=== "Python"

    ```python title="talk.py"
    displace = slope.Snippet.fn("displace", returns=3)

    def animate(t):
        V = displace.map(V0[:, 0], V0[:, 1], V0[:, 2])   # one call per vertex
        mesh.updateMesh(V * slope.Snippet.get("envelope"))

    mesh.updater = animate
    ```

In [pure C++](../tutorial.md), load the file with `Snippet::load("snippets.lua")`. The path starts from the data folder of the project.

??? note "```Snippet::Value Snippet::get(const std::string& name)```"
    The value of a snippet, a table key, a parameter or a value [computed in C++/Python](#doing-the-heavy-computation-in-cpython). It is computed at most once per frame. If the name is unknown or the snippet fails, you get a `Value` with `n == 0`, which converts to zero.

    In Python, you get a number or a numpy array, and `None` if the name is unknown or the snippet fails.

In C++, a `Value` knows its number of components `n`. You can assign it to a `scalar`, `float`, `int`, `bool`, `vec2`, `vec` or `RGBA`. When you pass it directly to a function, say which type you want:

```c++
integrate(Snippet::get("center").v2(), Snippet::get("radius").num());
```

### Doing the heavy computation in C++/Python

If a heavy computation depends on a snippet, do it in C++/Python and give the result a name, so that snippets and shaders can read it:

=== "C++"

    ```c++
    Snippet::derive("energy", [](const TimeObject&) { return totalEnergy(); });
    ```

=== "Python"

    ```python
    slope.Snippet.derive("energy", lambda: total_energy())
    ```

??? note "```Snippet::derive(name, f)```"
    - ```name``` the name of the result, read like any other
    - ```f``` a callable of `const TimeObject&` returning `scalar`, `vec2`, `vec` or a `Value`

    Computed the first time it is read in a frame, and not computed at all if nothing reads it.

If you list the values it depends on, it is recomputed only when one of them changes:

=== "C++"

    ```c++
    Snippet::derive("energy", {"center", "radius"}, std::function<scalar(const TimeObject&)>(
        [](const TimeObject&) {
            return integrate(Snippet::get("center").v2(), Snippet::get("radius").num());
        }));
    ```

=== "Python"

    ```python
    def energy():
        return integrate(slope.Snippet.get("center"), slope.Snippet.get("radius"))

    slope.Snippet.derive("energy", ["center", "radius"], energy)
    ```

??? note "```Snippet::derive(name, {deps...}, f)```"
    - ```deps``` the names it is computed from

    Recomputed only when one of `deps` has changed since the previous frame. Otherwise the previous result is returned. In C++, you have to wrap the lambda in a `std::function`, because the compiler cannot guess its return type.

In the same way, in C++, you can skip an expensive rebuild when nothing changed:

```c++
if (Snippet::dirty({"center", "radius"}))
    rebuild();                       // skipped while they do not change
```

??? note "```bool Snippet::dirty(name | {names...}, const char* tag = nullptr)```"
    - ```names``` the values to watch
    - ```tag``` tells apart two calls written on the same line

    True on the first call, then each time one of the values has changed since the last check *at this place in the code*. Two places that check the same variable do not affect each other.

??? note "```long Snippet::changed(const std::string& name)```"
    A counter that goes up each time the value changes from one frame to the next. Use it to track changes yourself when you watch many names.

### Snippet textures

The same thing as [in a deck](#snippet-functions-in-shaders):

=== "C++"

    ```c++
    SnippetTexture::Spec sp;
    sp.fn = "profile";
    sp.u  = vec2(-6, 6);        // what the width covers
    fx->setTexture("profile", sp);
    ```

=== "Python"

    ```python
    sp = slope.SnippetTexture.Spec()
    sp.fn = "profile"
    sp.u = (-6, 6)              # what the width covers
    fx.setTexture("profile", sp)
    ```
