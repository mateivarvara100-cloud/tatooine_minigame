#version 410 core

layout(location = 0) in vec2 vPoz;
layout(location = 1) in vec2 vUv;        // x < 0 = forma plina, fara litera
layout(location = 2) in vec4 vCuloare;

out vec2 fUv;
out vec4 fCuloare;

uniform vec2 ecran;                      // latimea si inaltimea in care sunt date pozitiile

void main() {
    fUv = vUv;
    fCuloare = vCuloare;
    gl_Position = vec4(vPoz.x / ecran.x * 2.0 - 1.0, 1.0 - vPoz.y / ecran.y * 2.0, 0.0, 1.0);
}
