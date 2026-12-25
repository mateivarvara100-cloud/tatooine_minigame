#version 410 core

layout(location = 0) in vec3 poz;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec4 culoare;
layout(location = 3) in float fel;

uniform mat4 vedereProiectie;
uniform vec3 pozCamera;
uniform float furtuna;

out vec2 fUv;
out vec4 fCuloare;
flat out int fFel;
out float fCeata;

void main() {
	fUv = uv;
	fCuloare = culoare;
	fFel = int(fel + 0.5);
	fCeata = exp(-pow(length(poz - pozCamera) * furtuna * 0.8, 1.6) * (fFel == 0 || fFel == 1 ? 0.5 : 1.0));
	gl_Position = vedereProiectie * vec4(poz, 1.0);
}
