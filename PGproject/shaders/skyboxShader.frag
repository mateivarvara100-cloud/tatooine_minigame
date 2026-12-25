#version 410 core

in vec3 textureCoordinates;
out vec4 color;

uniform samplerCube skybox;
uniform float acoperit;
uniform vec3 culoareCeata;
uniform vec3 drumVant;

float zgomot(vec2 p)
{
    vec2 i = floor(p), f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    vec4 h = fract(sin(vec4(dot(i, vec2(127.1, 311.7)), dot(i + vec2(1, 0), vec2(127.1, 311.7)),
        dot(i + vec2(0, 1), vec2(127.1, 311.7)), dot(i + vec2(1, 1), vec2(127.1, 311.7)))) * 43758.5453);
    return mix(mix(h.x, h.y, f.x), mix(h.z, h.w, f.x), f.y);
}

void main()
{
    color = texture(skybox, textureCoordinates);
    if (acoperit <= 0.0) return;
    vec3 dir = normalize(textureCoordinates);
    float val = 0.88 + 0.24 * zgomot(dir.xz * 5.0 + dir.y * 3.0 - drumVant.xz * 0.012);
    float des = clamp(acoperit * mix(1.6, 0.92, smoothstep(0.0, 0.8, dir.y)), 0.0, 1.0);
    color.rgb = mix(color.rgb, culoareCeata * val, des);
}
