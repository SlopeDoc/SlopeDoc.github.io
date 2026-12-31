// a gyroid cut in a shape, with its camera and its light
#define MARCH_STEPS 400
#include <sdf.glsl>
#include <raymarch.glsl>

float shape(vec3 p);

float sceneSDF(vec3 p) {
    float d = abs(dot(sin(7.0 * p), cos(7.0 * p.yzx))) / 12.0 - 0.03;
    return 0.8 * opSmoothIntersect(d, shape(p), 0.02);
}

void main() {
    vec2 uv = 2.4 * (gl_FragCoord.xy - 0.5 * iResolution) / iResolution.y;
    vec3 ro = vec3(uv, 2.0), rd = vec3(0.0, 0.0, -1.0), pos;
    vec3 sun = normalize(vec3(0.6, 1.0, 1.2));
    float a = 0.5 * iTime, b = 0.5;
    mat3 rx = mat3(1, 0, 0, 0, cos(b), -sin(b), 0, sin(b), cos(b));
    mat3 ry = mat3(cos(a), 0, sin(a), 0, 1, 0, -sin(a), 0, cos(a));
    mat3 view = ry * rx;
    ro = view * ro; rd = view * rd; sun = view * sun;
    if (dot(uv, uv) > 1.25) discard;
    ro += (2.0 - sqrt(max(1.25 - dot(uv, uv), 0.0))) * rd;
    if (!marchScene(ro, rd, pos) || length(pos) > 1.25) discard;
    vec3 n = sceneNormal(pos);
    vec3 inside = vec3(0.91, 0.64, 0.49), outside = vec3(0.24, 0.55, 0.54);
    vec3 albedo = mix(inside, outside, smoothstep(-0.06, -0.02, shape(pos)));
    float light = 0.35 + 0.75 * max(dot(n, sun), 0.0) * softShadow(pos + 0.01 * n, sun, 0.02, 1.6, 12.0);
    fragColor = vec4(albedo * light * (0.4 + 0.6 * ambientOcclusion(pos, n)) + 0.1 * fresnel(rd, n, 4.0), 1.0);
}
