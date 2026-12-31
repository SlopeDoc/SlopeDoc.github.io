// A rational function in the complex plane, its zeros and poles move.
#include <complex.glsl>
#include <colormap.glsl>

void main() {
    vec2 z = 4.2 * (gl_FragCoord.xy - 0.5 * iResolution) / iResolution.y;
    float t = 0.35 * iTime;
    vec2 w = vec2(1.0, 0.0);
    for (int i = 0; i < 3; i++) {
        float a = t + 2.0944 * float(i);
        w = cmul(w, z - (0.8 + 0.25 * sin(1.3 * t)) * vec2(cos(a), sin(a)));
        w = cdiv(w, z - 1.7 * vec2(cos(1.05 - 0.6 * a), 0.6 * sin(1.05 - 0.6 * a)));
    }
    vec3 color = domainColorGrid(w, 12);
    color = mix(vec3(dot(color, vec3(0.3, 0.6, 0.1))), color, 0.6); // softer colors
    fragColor = vec4(mix(color, vec3(1.0), 0.15), 1.0);
}
