---
title: Interacting with the 3D scene
---
<video src="../../../static/shader_polyscope.mp4" muted autoplay loop controls width="100%" >
</video>

Shaders are rendered on top of polyscope. But you can make the two work together!
For instance, if you are doing any form of raytracing, by using the [Shader STL](stdlib.md)'s "camera.glsl", you can generate rays that follow the polyscope camera! (If you want to do custom stuff, polyscope camera is passed as uniforms).


```glsl
#include <camera.glsl>
void main() {
    vec3 ro, rd;
    polyscopeRay(ro, rd);
    // trace against ro/rd here
}
```

??? "Sharing the screen instead of the scene"
    A 2D shader has a similar problem. It draws in its own rectangle, so
    `gl_FragCoord.xy / iResolution` is a position in this rectangle, not in the window. Use
    `screenPoint()` to get the position of the current pixel in the window, `0..1` with `y` up,
    wherever the shader is placed and whatever its resolution.

    [`vec2` parameters](../../live/params.md) use the same coordinates, so an object drawn by the
    shader stays exactly under the point you drag.


## Using polyscope depth buffer

With the depth buffer of polyscope, a shader knows which of its objects are behind the 3D scene, and can hide them. Call `visibleOverScene` (or any of the `scene*` functions in `camera.glsl`), and slope gives the depth buffer to the shader automatically.

## Minimal example

=== "C++"

    ```c++ title="main.cpp"
    #include "slope.h"
    using namespace slope;

    Slideshow show;

    int main(int argc, char** argv) {
        show.init("scene_demo", argc, argv);
        show << Mesh::Add("spot.obj");
        show << Shader::FromFile("occluded.frag")->at(CENTER);
        show.run();
        return 0;
    }
    ```

=== "Deck format"

    ```yaml title="deck.yaml"
    slides:
      - frame:
          - mesh: spot.obj
          - shader: occluded.frag
            at: screen
    ```

```glsl title="occluded.frag"
#include <camera.glsl>
#include <sdf.glsl>
#include <raymarch.glsl>

float sceneSDF(vec3 p) {
    vec3 q = p - vec3(0.9, 0.3, 0.0);
    float a = sdSphere(q, 0.22);
    vec3 orbit = vec3(0.22 * sin(iTime), 0.22 * cos(iTime), 0.0);
    float b = sdSphere(q - orbit, 0.13);
    return opSmoothUnion(a, b, 0.15);
}

void main() {
    vec3 ro, rd; polyscopeRay(ro, rd);
    vec3 pos;
    if (marchScene(ro, rd, pos) && visibleOverScene(pos)) {
        vec3 n = sceneNormal(pos);
        fragColor = vec4(shadeDefault(pos, n, rd, vec3(0.85, 0.25, 0.25), vec3(1.0)), 1.0);
    } else {
        discard;   // let the mesh show through instead
    }
}
```


??? note "When you need to activate the depth buffer"
    To know if a shader needs the depth buffer, slope looks for these functions in the text of the shader, but not in the files it includes. If you only call `visibleOverScene` in a file of your own that you `#include`, slope does not see it. In that case, call `shader->useSceneDepth()` once from C++.
