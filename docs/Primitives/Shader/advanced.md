---
title: Advanced shader usage
---

This page describes the more advanced features that could be used to implement your more advanced GPU programs for live-demos.

A program can use several shaders, called passes. Create them in C++/Python, then [register](../../../deck/objects) them. They run in the order you add them to the
slide, and the `updater` of each one runs right after it has
drawn.

The tables give the C++ signatures. The functions have the same names and arguments in Python, where vectors and arrays are numpy arrays. The differences are given below each table.

## Render target

Each pass draws into its own image, the render target. Its resolution does not depend on the
size of the shader on the slide.

| Signature | Effect |
| --- | --- |
| `static ShaderPtr FromFile(const path& file, int w = 0, int h = 0)` | `w`/`h` set the render resolution, `<= 0` keeps the window's own |
| `static ShaderPtr Add(const std::string& src, int w = 0, int h = 0)` | same, from a source string |
| `void setResolution(int w, int h)` | render resolution in pixels, what `iResolution` reports |
| `int bufferWidth() const` / `int bufferHeight() const` | that resolution |
| `void setFloatBuffer(bool on = true)` | store 32-bit floats (RGBA32F) instead of 8-bit values |
| `void setFilter(Filter f)` | how other passes sample this target |
| `void setWrap(Wrap w)` | `Wrap::Clamp` (default) or `Wrap::Repeat` |
| `void setHidden(bool on = true)` | render every frame, but never show the result on the slide |

=== "C++"

    ```c++
    enum class Shader::Filter { Nearest, Linear };
    enum class Shader::Wrap   { Clamp, Repeat };
    ```

=== "Python"

    ```python
    slope.Shader.Filter.Nearest   # or Linear
    slope.Shader.Wrap.Clamp       # or Repeat
    ```

A hidden pass only runs if you add it to the slide. If a pass stores data for a simulation
rather than an image, use `setFloatBuffer()` and `Filter::Nearest`.

## Array uniforms

A uniform array in the shader takes its values from a vector:

```glsl
uniform float energies[64];
uniform int   energies_count;   // optional, how many were written
```

| Signature | Effect |
| --- | --- |
| `void set(const std::string& name, const std::vector<float>& v)` | upload once, also `vec2` and `vec` vectors |
| `void bindArray(const std::string& name, std::function<std::vector<float>()> f)` | re-read every frame, like `bind` |

In Python, use `fx.setArray(name, values)`. To change the values every frame, call it in the `updater`.

Extra values beyond the declared length are ignored, and `<name>_count` is the number of
values written. A shader can only hold a few thousand floats as uniforms, so use arrays for a
few hundred values at most. For a grid, use a texture. For more data, use a buffer.

## Textures

A pass reads images through named samplers. Declare a sampler in the shader, then set its
source from C++/Python:

```glsl
uniform sampler2D noise;
uniform vec2      noise_size;   // optional, its size in pixels
```

=== "C++"

    ```c++
    fx->setTexture("noise", "noise.png");
    ```

=== "Python"

    ```python
    fx.setTexture("noise", "noise.png")
    ```

The two are linked by their name, like any other uniform. If the shader declares
`<name>_size`, it receives the size of the texture.

| Signature | Source bound to `name` |
| --- | --- |
| `void setTexture(const std::string& name, const path& image_file, Filter f = Filter::Linear, Wrap w = Wrap::Clamp)` | an image file, loaded once |
| `void setTexture(const std::string& name, const ShaderPtr& src, int attachment = 0)` | another pass's current output |
| `void setTextureSelf(const std::string& name, int attachment = 0)` | this pass's previous frame (ping-pong) |
| `void setTexture(const std::string& name, const float* data, int w, int h, int comps = 1, Filter f = Filter::Linear, Wrap wrap = Wrap::Clamp)` | a CPU array as a float texture |
| `void setTexture(const std::string& name, const std::vector<float>& data, int w, int h, int comps = 1, Filter f = Filter::Linear, Wrap wrap = Wrap::Clamp)` | same, from a vector |
| `void clearTexture(const std::string& name)` | unbind, freeing the texture if the pass owned one |
| `void clearTextures()` | the same for all of them |
| `void retainTextures(const std::vector<std::string>& names)` | drop every file-backed texture whose name is not listed |

In Python, `fx.setTexture(name, array)` reads the size from the array, of shape `(h, w)` or `(h, w, comps)`. `retainTextures` exists only in C++.

`comps` is the number of components per texel, 1 to 4 (R, RG, RGB, RGBA). The array versions
read `w * h * comps` floats, row by row. If you call them again with the same size and number
of components, the texture is updated in place, so sending new data every frame is fast.

`setTextureSelf` creates a second target and switches between the two, so the shader can read
the previous frame while it writes the current one.

The number of textures per pass depends on your graphics driver. It is at least 16, and usually 32.
One of them is reserved for the depth buffer of the scene.

### ShaderToy channels

`iChannel0..3` are four reserved texture names, already declared for you:

```glsl
uniform sampler2D iChannel0;             // .. iChannel3
uniform vec3      iChannelResolution[4]; // (w, h, 1) per channel
```

`setChannel`, `setChannelSelf`, `setData` and `clearChannel` do the same as the functions
above, for these reserved names, so a shader written for ShaderToy runs here unchanged. For
your own shaders, prefer named textures. They do the same thing, and you don't have to
remember what was in channel 2.

## Multiple render targets

A shader can write up to four outputs. `fragColor` is output 0 and is already declared, so do
not declare it again. Declare the others yourself:

```glsl
layout(location = 1) out vec4 oPosition;
```

| Signature | Effect |
| --- | --- |
| `void setTargets(int n)` | number of outputs, 1 to 4 |
| `int targets() const` | that number, only in C++ |

The slide always shows output 0. To read the others, use `setTexture(name, src, attachment)`
in a later pass, or `readback(out, attachment)` from the CPU.

## Storage buffers

The shader can read *and write* these buffers. They are the only way for a fragment shader to
write anywhere other than its own pixel:

```glsl
layout(std430, binding = 0) buffer Density { uint density[]; };
```

| Signature | Effect |
| --- | --- |
| `void setBuffer(int binding, const void* data, std::size_t bytes)` | upload, creating the buffer if needed |
| `template<class T> void setBuffer(int binding, const std::vector<T>& v)` | same, `v.size() * sizeof(T)` bytes |
| `void allocBuffer(int binding, std::size_t bytes)` | create a buffer filled with zeros |
| `bool readBuffer(int binding, void* dst, std::size_t bytes) const` | read back, or `false` if there is no buffer at that binding |
| `template<class T> bool readBuffer(int binding, std::vector<T>& v) const` | same, into a vector you have already sized |
| `void clearBufferData(int binding, unsigned int value = 0)` | fill the whole buffer with `value`, on the GPU (needs GL 4.3, does nothing on older versions) |
| `void shareBuffer(int binding, const ShaderPtr& src, int src_binding)` | use the buffer of another pass |
| `void clearBuffer(int binding)` | stop using this buffer. Its memory is freed when no pass uses it |

In Python, `setBuffer(binding, array)` sends the bytes of the array, so its `dtype` must be the type declared in the shader.
`readBuffer(binding, array)` fills an array that you have already created.

If the size does not change, `setBuffer` reuses the same memory, so you can call it every
frame. What a pass writes is visible to the later passes of the same frame, and to
`readBuffer` (slope issues a memory barrier after every draw).

With `shareBuffer`, two passes use the same buffer, with no copy. Add the pass that writes it
to the slide first, and create its buffer at `src_binding` before you share it. You can then
read the buffer in C++/Python from either pass, even if the shader does not declare it.

Core GLSL has `atomicAdd`, `atomicMin`, `atomicMax`, `atomicExchange` and
`atomicCompSwap` on `uint` and `int`, but nothing on `float`. To add up real
numbers, multiply them by a fixed scale, store them as integers, and divide by the scale when
you read them. Choose the scale so that (number of values added) × (largest value) × scale
stays well under 2³², because there is no error if it overflows.

## Readback

| Signature | Returns |
| --- | --- |
| `bool readback(std::vector<float>& out, int attachment = 0) const` | the whole output, 4 floats per texel, row by row from the bottom. `false` if nothing has been rendered yet |
| `RGBA readbackMean(int attachment = 0) const` | the mean of the output |
| `RGBA readbackPixel(int x, int y, int attachment = 0) const` | one texel |

In Python, `readback()` returns an array of shape `(h, w, 4)` with the first row on top, or `None` if nothing has been rendered yet.

Values from an 8-bit target are between 0 and 1, values from a float target are exact. These
three functions wait until the GPU has finished. If you call them every frame, this wait costs
more than the copy of the data. It is cheaper to compute the result on the GPU and read only a
few bytes from a buffer, as in the example below.

An `updater` runs after its pass has drawn, so if you read there, you get the frame that was
just rendered.

## Full example

This program uses everything above. It simulates 65536 particles, stored in a float texture.
The first pass moves the particles and counts them in a density grid, with atomic operations.
The second pass draws the grid in color. The GPU also computes the largest density, and the
CPU reads it back (only four bytes) to scale the colors.

=== "main.cpp"

    ```c++
    #include "slope.h"
    #include <vector>
    #include <cmath>
    using namespace slope;

    DeckLoader deck;

    constexpr int   N    = 256;     // N*N particles, one texel each
    constexpr int   GRID = 128;     // density grid, GRID*GRID cells
    constexpr int   M    = 64;      // the CPU field's resolution
    constexpr float FIX  = 4096.0f; // fixed-point scale, shared with the shaders

    int main(int argc, char** argv) {
        deck.init("shader_io", "deck.yaml", argc, argv);

        // a field computed on the CPU, uploaded once as a data texture
        std::vector<float> weight(M * M);
        for (int y = 0; y < M; ++y)
            for (int x = 0; x < M; ++x) {
                float dx = (x + 0.5f) / M * 2.f - 1.f;
                float dy = (y + 0.5f) / M * 2.f - 1.f;
                weight[y * M + x] = std::exp(-6.f * (dx * dx + dy * dy));
            }

        // pass 1 : the simulation, compute only
        auto sim = Shader::FromFile("sim.frag", N, N);
        sim->setFloatBuffer();                    // state, not color
        sim->setFilter(Shader::Filter::Nearest);  // a texel is a particle
        sim->setTextureSelf("state");             // last frame's state
        sim->setTexture("field", weight, M, M);   // the CPU field
        sim->setHidden();
        sim->allocBuffer(0, GRID * GRID * sizeof(unsigned));   // density grid
        sim->allocBuffer(1, sizeof(unsigned));                 // peak density
        sim->set("uAttract", 0.35f);

        // pass 2 : the view, reading what pass 1 filled
        auto view = Shader::FromFile("view.frag", 900, 900);
        view->shareBuffer(0, sim, 0);   // one grid, two passes, no copy
        view->shareBuffer(1, sim, 1);   // read from C++ below, never declared in view.frag

        float peak = 1.f;
        view->bind("uPeak", [&peak] { return peak; });

        // last updater of the frame : read the reduction, then zero both
        // accumulators for the next one
        view->updater = [view, &peak](TimeObject) {
            unsigned raw = 0;
            view->readBuffer(1, &raw, sizeof(raw));            // 4 bytes across the bus
            peak = 0.95f * peak + 0.05f * std::max(1.f, float(raw) / FIX);
            view->clearBufferData(0);
            view->clearBufferData(1);
        };

        deck.registerObject("sim", sim);
        deck.registerObject("view", view);
        deck.run();
        return 0;
    }
    ```

=== "talk.py"

    ```python
    import numpy as np
    import slope

    N = 256        # N*N particles, one texel each
    GRID = 128     # density grid, GRID*GRID cells
    M = 64         # the CPU field's resolution
    FIX = 4096.    # fixed-point scale, shared with the shaders

    deck = slope.DeckLoader()
    deck.init("shader_io", "deck.yaml")

    # a field computed on the CPU, uploaded once as a data texture
    x = (np.arange(M) + 0.5) / M * 2 - 1
    weight = np.exp(-6 * (x[None, :]**2 + x[:, None]**2)).astype(np.float32)

    # pass 1 : the simulation, compute only
    sim = slope.Shader.FromFile("sim.frag", N, N)
    sim.setFloatBuffer()                          # state, not color
    sim.setFilter(slope.Shader.Filter.Nearest)    # a texel is a particle
    sim.setTextureSelf("state")                   # last frame's state
    sim.setTexture("field", weight)               # the CPU field
    sim.setHidden()
    sim.allocBuffer(0, GRID * GRID * 4)           # density grid, 4 bytes per uint
    sim.allocBuffer(1, 4)                         # peak density
    sim.set("uAttract", 0.35)

    # pass 2 : the view, reading what pass 1 filled
    view = slope.Shader.FromFile("view.frag", 900, 900)
    view.shareBuffer(0, sim, 0)   # one grid, two passes, no copy
    view.shareBuffer(1, sim, 1)   # read from Python below, never declared in view.frag

    peak = 1.
    raw = np.zeros(1, dtype=np.uint32)
    view.bind("uPeak", lambda: peak)

    # last updater of the frame : read the reduction, then zero both
    # accumulators for the next one
    def reduce(t):
        global peak
        view.readBuffer(1, raw)                   # 4 bytes across the bus
        peak = 0.95 * peak + 0.05 * max(1., raw[0] / FIX)
        view.clearBufferData(0)
        view.clearBufferData(1)

    view.updater = reduce

    deck.registerObject("sim", sim)
    deck.registerObject("view", view)
    deck.run()
    ```

=== "deck.yaml"

    ```yaml
    slides:
      - frame:
          - object: sim      # producer first
          - object: view
            at: CENTER
    ```

=== "sim.frag"

    ```glsl
    // one texel = one particle : rg = position, ba = velocity
    uniform sampler2D state;    // this shader's previous frame
    uniform sampler2D field;    // the CPU field

    layout(std430, binding = 0) buffer Density { uint density[]; };
    layout(std430, binding = 1) buffer Peak    { uint peak[]; };

    uniform float uAttract;

    const float DT   = 0.008;
    const float FIX  = 4096.0;
    const int   GRID = 128;

    float hash(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }

    void main() {
        ivec2 id = ivec2(gl_FragCoord.xy);
        vec4 s = texelFetch(state, id, 0);
        vec2 p = s.xy, v = s.zw;

        if (iFrame < 1) {                     // seeded here, nothing uploaded at startup
            float a = 6.2831853 * hash(vec2(id));
            float r = 0.25 + 0.55 * hash(vec2(id) + 7.0);
            p = r * vec2(cos(a), sin(a));
            v = 0.9 * sqrt(r) * vec2(-sin(a), cos(a));
        }

        float w = texture(field, p * 0.5 + 0.5).r;
        vec2  g = -uAttract * p / pow(dot(p, p) + 0.01, 1.5);
        v += g * (1.0 + 3.0 * w) * DT;
        p += v * DT;

        ivec2 cell = ivec2((p * 0.5 + 0.5) * float(GRID));
        if (all(greaterThanEqual(cell, ivec2(0))) && all(lessThan(cell, ivec2(GRID)))) {
            uint before = atomicAdd(density[cell.y * GRID + cell.x], uint(FIX));
            atomicMax(peak[0], before + uint(FIX));       // the reduction
        }

        fragColor = vec4(p, v);               // the next frame's state
    }
    ```

=== "view.frag"

    ```glsl
    #include <colormap.glsl>

    layout(std430, binding = 0) buffer Density { uint density[]; };

    uniform float uPeak;

    const float FIX  = 4096.0;
    const int   GRID = 128;

    void main() {
        vec2 uv = gl_FragCoord.xy / iResolution;
        ivec2 cell = clamp(ivec2(uv * float(GRID)), ivec2(0), ivec2(GRID - 1));
        float d = float(density[cell.y * GRID + cell.x]) / FIX;
        fragColor = vec4(inferno(clamp(d / uPeak, 0.0, 1.0)), 1.0);
    }
    ```

Each frame runs in this order:

1. `sim` draws. It fills the grid and writes the new state of the particles.
2. `view` draws. It reads the grid.
3. The updater of `view` runs. It reads the largest density, then sets both buffers to zero for
   the next frame.

The buffers have to be reset in the updater of `view`, not of `sim`. The updater of `sim` runs
before `view` draws, so `view` would get an empty grid.
