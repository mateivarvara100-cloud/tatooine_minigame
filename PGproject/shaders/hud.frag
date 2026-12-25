#version 410 core

in vec2 fUv;
in vec4 fCuloare;
out vec4 fragmentColour;

uniform sampler2D atlas;

void main() {
    float d = texture(atlas, max(fUv, vec2(0.0))).r;
    float w = max(fwidth(d) * 0.7, 0.001);
    if (fUv.x < 0.0) { fragmentColour = fCuloare; return; }

    float litera = smoothstep(0.5 - w, 0.5 + w, d);
    float a = max(litera, 0.6 * smoothstep(0.12, 0.42, d));
    fragmentColour = vec4(mix(vec3(0.02, 0.03, 0.05), fCuloare.rgb, litera / max(a, 0.001)), a * fCuloare.a);
}
