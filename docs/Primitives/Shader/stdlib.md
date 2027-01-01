---
title: A Shader "STL" 
---

Most shaders use a fairly common codebase (Inigo's sdfs, colormaps, camera handling, etc...). To avoid having to recode everything every time, slope offers common shader functions!

Here are the files you can include in your shaders, with their functions and small examples:

=== "camera.glsl"

    | Function | Meaning |
    | --- | --- |
    | `lookAtRay(ro, target, lens, out rd)` | ray through this pixel for a camera at `ro` looking at `target` |
    | `orbitRayAt(orbit, radius, target, out ro, out rd)` | camera on a sphere around `target`, `orbit` = (yaw, pitch) in 0..1 |
    | `orbitRayTarget(radius, target, out ro, out rd)` | driven by the cursor while hovered, a fixed 3/4 view otherwise |
    | `orbitRay(out ro, out rd)` | `orbitRayTarget` with a stock radius/target |
    | `screenPoint()` | this fragment's position on the window, 0..1 with y up, whatever rectangle the shader is drawn into |
    | `screenToLocal(s)` | the inverse, from a window position to the uv of this shader |
    | `screenAspect()` | aspect ratio of the window (`iAspect` is the one of the shader's rectangle) |
    | `polyscopeNDC()` | this fragment's position in polyscope's normalised device coordinates |
    | `polyscopeRay(out ro, out rd)` | the ray polyscope itself would trace through this fragment |
    | `polyscopeDepth(world_pos)` | depth of a world point, in polyscope's depth-buffer convention |
    | `sceneDepthHere()` | polyscope's depth at this fragment (1.0 = nothing drawn there) |
    | `visibleOverScene(world_pos)` | is `world_pos` visible in front of polyscope's geometry |
    | `sceneEyeDistance()` | linear eye-space distance to polyscope's geometry here |
    | `sceneClearance(world_pos)` | signed distance (world units) from `world_pos` to the 3D scene |
    | `sceneOcclusion(world_pos, fade)` | soft occlusion, 0..1, easing over `fade` world units |
    | `sceneWorldPos()` | world-space position of the 3D scene's surface at this fragment |

    A raymarched scene with an orbit camera, without any C++/Python for the camera:

    ```glsl
    #include <sdf.glsl>
    #include <raymarch.glsl>

    float sceneSDF(vec3 p) {
        return opSmoothUnion(sdSphere(p, 1.0), sdPlane(p, vec3(0,1,0), 1.0), 0.3);
    }

    void main() {
        vec3 ro, rd;
        orbitRay(ro, rd);
        vec3 pos;
        vec3 col = vec3(1.0);
        if (marchScene(ro, rd, pos))
            col = shadeDefault(pos, sceneNormal(pos), rd, vec3(0.8), vec3(1.0));
        fragColor = vec4(col, 1.0);
    }
    ```

    A similar scene, but with polyscope's camera, and hidden by the meshes in front of it. Calling `visibleOverScene` turns depth compositing on, no C++/Python needed (see [The 3D Scene](../scene)):

    ```glsl
    #include <camera.glsl>
    #include <sdf.glsl>
    #include <raymarch.glsl>

    float sceneSDF(vec3 p) { return sdSphere(p - vec3(0,1,0), 0.6); }

    void main() {
        vec3 ro, rd; polyscopeRay(ro, rd);
        vec3 pos;
        if (marchScene(ro, rd, pos) && visibleOverScene(pos))
            fragColor = vec4(shadeDefault(pos, sceneNormal(pos), rd, vec3(0.8), vec3(1.0)), 1.0);
        else
            discard;   // let the 3D scene show through
    }
    ```

=== "sdf.glsl"

    Signed distance fields: negative inside, zero on the surface, positive outside.

    **2D**

    | Function | Meaning |
    | --- | --- |
    | `sdCircle(p, r)` | |
    | `sdBox2(p, half_size)` | |
    | `sdRoundBox2(p, half_size, r)` | uniform corner radius |
    | `sdSegment2(p, a, b)` | |
    | `sdNgon(p, r, n)` | regular n-gon, circumradius r |
    | `sdTriangle(p, p0, p1, p2)` | exact, any winding |
    | `sdArc(p, sc, ra, rb)` | ring wedge; `sc` = (sin,cos) of the half-aperture |
    | `sdPie(p, c, r)` | filled pie slice; `c` = (sin,cos) of the half-aperture |

    **3D**

    | Function | Meaning |
    | --- | --- |
    | `sdSphere(p, r)` | |
    | `sdPlane(p, n, h)` | |
    | `sdBox(p, half_size)` | |
    | `sdRoundBox(p, half_size, r)` | uniform corner radius |
    | `sdTorus(p, t)` | `t` = (major radius, minor radius) |
    | `sdCapsule(p, a, b, r)` | |
    | `sdCylinder(p, h, r)` | capped, y-axis |
    | `sdCappedCone(p, a, b, ra, rb)` | frustum between two points; either radius may be 0 for a plain cone |
    | `sdRoundCone(p, a, b, r1, r2)` | like `sdCapsule` but tapered, smooth tip |
    | `sdEllipsoid(p, r)` | approximate distance; `r` = the three semi-axes |

    **Combining**

    | Function | Meaning |
    | --- | --- |
    | `opUnion(a, b)` / `opIntersect(a, b)` / `opSubtract(a, b)` | `b` minus `a` |
    | `opSmoothUnion(a, b, k)` / `opSmoothIntersect(a, b, k)` / `opSmoothSubtract(a, b, k)` | filleted by `k` |
    | `opShell(d, t)` | hollow shell, thickness `2t` |
    | `opRound(d, r)` | rounds any field's sharp edges, apply before combining |

    **Domain**

    | Function | Meaning |
    | --- | --- |
    | `opRepeat(p, c)` / `opRepeat2(p, c)` | tile space with period `c` |
    | `opMirrorX(p)` | mirror across x = 0 |
    | `opRotateY(p, a)` / `opRotate2(p, a)` | |

    A capped cone, a round cone and an ellipsoid, over a checkered ground (see the `raymarch.glsl` tab):

    ```glsl
    #include <sdf.glsl>
    #include <raymarch.glsl>

    float sceneSDF(vec3 p) {
        float cone   = sdCappedCone(p - vec3(-1.7, -0.7, 0.0), vec3(0), vec3(0, 1.2, 0), 0.6, 0.25);
        float rcone  = sdRoundCone (p - vec3( 0.0, -0.7, 0.0), vec3(0), vec3(0, 1.2, 0), 0.6, 0.1);
        float ell    = sdEllipsoid (p - vec3( 1.7,  0.05, 0.0), vec3(0.7, 0.45, 0.5));
        float ground = sdPlane(p, vec3(0,1,0), 0.7);
        return opUnion(opUnion(opUnion(cone, rcone), ell), ground);
    }

    void main() {
        vec3 ro, rd;
        orbitRayTarget(7.0, vec3(0.0), ro, rd);
        vec3 col = vec3(1.0);
        vec3 pos;
        if (marchScene(ro, rd, pos)) {
            vec3 n = sceneNormal(pos);
            float chk = checker(pos.xz, 0.5);
            col = shadeDefault(pos, n, rd, mix(vec3(0.85), vec3(0.55), chk), vec3(1.0));
        }
        fragColor = vec4(col, 1.0);
    }
    ```

    The 2D shapes, without raymarching, colored where the distance is negative:

    ```glsl
    #include <sdf.glsl>

    void main() {
        vec2 uv = (gl_FragCoord.xy / iResolution) * 2.0 - 1.0;
        uv.x *= iAspect;
        vec2 p = uv * 2.2;

        float tri = sdTriangle(p - vec2(-1.5, 0.0), vec2(-0.6,-0.5), vec2(0.6,-0.5), vec2(0.0,0.7));
        float arc = sdArc(p, vec2(sin(0.9), cos(0.9)), 0.7, 0.12);
        float pie = sdPie(p - vec2(1.5, 0.0), vec2(sin(1.0), cos(1.0)), 0.7);

        vec3 col = vec3(1.0);
        col = mix(col, vec3(0.85,0.2,0.2), 1.0 - smoothstep(0.0, 0.01, tri));
        col = mix(col, vec3(0.2,0.55,0.9), 1.0 - smoothstep(0.0, 0.01, arc));
        col = mix(col, vec3(0.2,0.75,0.35), 1.0 - smoothstep(0.0, 0.01, pie));
        fragColor = vec4(col, 1.0);
    }
    ```

=== "raymarch.glsl"

    Sphere tracing of an SDF, and functions to shade the result. If you include this file, your shader must define `sceneSDF(vec3 p)`, otherwise it does not link, even if you use none of these functions.

    | Function | Meaning |
    | --- | --- |
    | `marchScene(ro, rd, out pos)` | walks the ray to the surface; returns whether it hit |
    | `marchDistance(ro, rd)` | distance along the ray, or `MARCH_MAX_DIST` if it escaped |
    | `sceneNormal(p)` | the SDF's gradient, by central differences |
    | `softShadow(ro, rd, mint, maxt, sharpness)` | shadow with soft edges |
    | `ambientOcclusion(p, n)` | how enclosed a point is |
    | `fresnel(rd, n, power)` | grazing-angle rim light |
    | `checker(p, scale)` | checkerboard in world-space plane coordinates |
    | `shadeDefault(p, n, rd, albedo, light_dir)` | one key light, soft shadow, ambient, rim |

    `MARCH_STEPS` / `MARCH_MAX_DIST` / `MARCH_EPS` are `#define`s. If the default steps are too coarse or go too far for your scene, define your own values before the `#include`. See the `sdf.glsl` tab above for a full scene using these.

=== "noise.glsl"

    Noise computed from a hash, with no textures and no seeds. The same input always gives the same output, so you can safely use it in a shader that reads its previous frame.

    | Function | Meaning |
    | --- | --- |
    | `hash11(p)` / `hash12(p)` / `hash13(p)` | scalar hash, float/vec2/vec3 input |
    | `hash22(p)` / `hash33(p)` | vec2/vec3 hash |
    | `valueNoise(p)` | 2D or 3D, quintic-interpolated lattice hash |
    | `gradientNoise(p)` | Perlin-style, -1..1 |
    | `fbm(p, octaves)` | fractal sum of `valueNoise`, 2D or 3D |
    | `ridgedFbm(p, octaves)` | creases instead of blobs |
    | `domainWarp(p, octaves, strength)` | noise whose input is distorted by another noise |
    | `worley(p)` | (nearest, second-nearest) cell-point distance |
    | `curlNoise(p, eps)` | divergence-free 2D flow |

    ```glsl
    #include <noise.glsl>

    void main() {
        vec2 uv = gl_FragCoord.xy / iResolution;
        float n = fbm(uv * 6.0 + iTime * 0.1, 5);
        fragColor = vec4(vec3(n), 1.0);
    }
    ```

=== "colormap.glsl"

    Scientific color maps, for `t` in 0..1. The sequential ones are perceptually uniform, which means that equal steps in `t` look like equal steps in brightness. This is not true of a simple rainbow.

    | Function | Meaning |
    | --- | --- |
    | `viridis(t)` / `magma(t)` / `inferno(t)` / `plasma(t)` / `turbo(t)` | perceptually uniform sequential maps (except turbo) |
    | `grayscale(t)` | |
    | `coolwarm(t)` | diverging, neutral color at `t = 0.5` |
    | `cosinePalette(t, offset, amp, freq, phase)` | Inigo Quilez's cosine-gradient formula, tunes a whole custom scheme from four vectors |
    | `remap(v, lo, hi)` | maps `v` to 0..1 across `[lo, hi]` |
    | `signedRemap(v, amplitude)` | signed `v` to 0..1, zero at 0.5, for a diverging map |
    | `hsv2rgb(c)` | good for an angle (phase, orientation, winding). A poor choice for a scalar, because hues have no natural order |
    | `isoline(v, spacing, grad, width_px)` | 1 on the isolines of `v`, constant pixel width |

    ```glsl
    #include <colormap.glsl>

    void main() {
        float density = gl_FragCoord.x / iResolution.x;
        fragColor = vec4(viridis(density), 1.0);
    }
    ```

=== "complex.glsl"

    Complex arithmetic on `vec2` (x = real, y = imaginary), and domain coloring, the standard way to show a whole complex function in one picture. It includes `<colormap.glsl>`, so you can use those functions too.

    | Function | Meaning |
    | --- | --- |
    | `cadd` / `csub` / `cmul` / `cdiv` / `cinv` / `cconj` | arithmetic |
    | `carg(a)` / `cabs(a)` | argument, modulus |
    | `cexp(a)` / `clog(a)` | |
    | `cpow(a, k)` / `cpow(a, b)` / `csqrt(a)` | real or complex exponent |
    | `csin(a)` / `ccos(a)` / `ctan(a)` | |
    | `mobius(z, a, b, c, d)` | (az+b)/(cz+d) |
    | `domainColor(w)` | hue = argument, brightness bands at doublings of `\|w\|` |
    | `domainColorGrid(w, spokes)` | `domainColor` plus argument contour lines |

    ```glsl
    #include <complex.glsl>
    #include <plot2d.glsl>

    void main() {
        vec2 z = plotPoint(-2.0, 2.0);
        vec2 w = cdiv(csub(cpow(z, 3.0), ONE), cadd(cmul(z, z), ONE));
        fragColor = vec4(domainColorGrid(w, 12), 1.0);
    }
    ```

=== "plot.glsl"

    Curves, grids and frames in **data** coordinates, with widths in pixels whatever the scale of the axes. The [plot primitives](../../plots/board) and their `views/<name>.glsl` files use it. `iWorld()` is the position in the view of the shader, and `iPixelXY()` the size of a pixel on each axis.

    | Function | Meaning |
    | --- | --- |
    | `sdGraph(p, fx, dfx, px)` | signed distance in pixels to the graph `y = f(x)`. It uses the slope `dfx`, so that steep parts are not thicker than flat ones |
    | `stroke(d_px, width_px)` | 1 inside a stroke of that width, antialiased |
    | `dashMask(p, vec2(mark, gap), px)` | a dash pattern along x, in pixels |
    | `gridAxis(v, step, pxv, width_px)` | lines every `step` data units, one axis |
    | `gridMask(p, step, px, width_px)` | both axes at once |
    | `axesMask(p, px, width_px)` | the two lines x = 0 and y = 0 |
    | `frameMask(p, lo, hi, px, width_px)` | a border just inside the data rectangle |
    | `dataAt(tex, span, x)` / `dataSlope(tex, span, x)` | a curve uploaded as a 1-D texture of values over `span`, and its slope |
    | `inSpan(x, span, pxx)` | 1 inside the interval the data covers |
    | `revealMask(x, span, u, pxx)` | draws the curve from left to right as `u` goes 0 → 1 |
    | `Ink` / `inkClear()` / `inkOver(k, col, a)` / `inkResolve(k)` | combines several colors with transparency, because a plot is drawn over the slide without a background. The first one you add stays on top |

    A single curve, drawn over the rest of the slide:

    ```glsl
    #include <plot.glsl>
    uniform sampler2D samples;
    uniform vec2  span;
    uniform vec4  color;
    uniform float line_width, reveal;

    void main() {
        vec2 px = iPixelXY(), p = iWorld();
        float a = color.a
                * stroke(sdGraph(p, dataAt(samples, span, p.x),
                                    dataSlope(samples, span, p.x), px), line_width)
                * inSpan(p.x, span, px.x)
                * revealMask(p.x, span, reveal, px.x);
        fragColor = vec4(color.rgb, a);
    }
    ```

=== "slide.glsl"

    Shortcuts for the `TimeObject` uniforms of the [basics](../basics#following-the-talk) page and for keyframes, to make a shader follow the steps of the talk.

    | Function | Meaning |
    | --- | --- |
    | `fadeIn(seconds)` / `fadeInSmooth(seconds)` | 0→1 over the first `seconds` of the slide |
    | `fadeOut(seconds)` | 1→0 |
    | `pulse(attack, release)` | rises then falls |
    | `fadeInAt(kf, seconds)` / `fadeInAtSmooth(kf, seconds)` | 0 before a keyframe, then ramps |
    | `onceAt(kf)` | goes from 0 to 1 at a keyframe, with no transition |
    | `betweenKeyframes(from_kf, to_kf)` | 1 only between two keyframes |
    | `stageAfter(kf, count)` / `stageAfterSmooth(kf, count, seconds)` | staged reveal, `count` steps |
    | `slideAlpha()` | smooth fade that follows the intro and outro of the shader |
    | `shaderTime()` | seconds since this shader appeared (does not reset per slide) |

    ```glsl
    #include <slide.glsl>

    void main() {
        vec3 col = vec3(0.2, 0.5, 0.9) * fadeInSmooth(0.6);
        if (afterKeyframe(reveal))
            col += vec3(0.8, 0.2, 0.2) * float(stageAfter(reveal, 3)) * 0.2;
        fragColor = vec4(col * slideAlpha(), 1.0);
    }
    ```

    Here `reveal` is the name of a keyframe of the deck. Slope adds it to the shader as a `#define`.

??? note "Include path resolution"
    Slope looks for an `#include`d file next to the file that includes it, then in the project data path, then in this library. The library is in `Options::ShaderPath`, by default the `src/shaders/` directory, also installed under `share/slope/shaders`. You can change it with the `SLOPE_SHADER_PATH` cmake cache variable.
