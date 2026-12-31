// A ball cut in a gyroid, in the same 3D space as the rest.
#include <camera.glsl>
#include <sdf.glsl>
#include <raymarch.glsl>

float sceneSDF(vec3 p) {
    float k = 7.6, a = 0.25 * iTime;
    vec3 q = vec3(cos(a) * p.x - sin(a) * p.y, sin(a) * p.x + cos(a) * p.y, p.z);
    vec3 s = k * q + vec3(0.0, 0.0, 0.5 * iTime);
    float g = abs(dot(sin(s), cos(s.yzx))) / (1.6 * k) - 0.035;
    return 0.8 * opSmoothIntersect(g, length(p) - 0.7, 0.02);
}

void main() {
    vec3 ro, rd, pos, sun = normalize(vec3(0.2, -0.7, 1.8));
    // the center of the scene goes in the middle of this picture
    vec2 middle = screenToLocal(vec2(0.5)) * iResolution;
    polyscopeRay(gl_FragCoord.xy - 0.5 * iResolution + middle, ro, rd);
    // start on the sphere around the ball
    float b = dot(ro, rd), h = b * b - dot(ro, ro) + 0.53;
    if (h > 0.0 && marchScene(ro + max(-b - sqrt(h), 0.0) * rd, rd, pos) && length(pos) < 0.75) {
        vec3 n = sceneNormal(pos);
        vec3 inside = vec3(0.91, 0.64, 0.49), outside = vec3(0.24, 0.55, 0.54);
        vec3 albedo = mix(inside, outside, smoothstep(0.66, 0.69, length(pos)));
        float light = 0.35 + 0.75 * max(dot(n, sun), 0.0) * softShadow(pos + 0.01 * n, sun, 0.02, 1.6, 12.0);
        fragColor = vec4(albedo * light * (0.4 + 0.6 * ambientOcclusion(pos, n)) + 0.1 * fresnel(rd, n, 4.0), 1.0);
        return;
    }
    // its shadow on the floor
    float t = (-0.85 - ro.z) / rd.z;
    if (rd.z > -0.01 || t < 0.0) discard;
    vec3 f = ro + t * rd;
    vec3 c = f - dot(f, sun) * sun;
    fragColor = vec4(0.0, 0.0, 0.0, 0.27 * smoothstep(0.78, 0.64, length(c)));
}
