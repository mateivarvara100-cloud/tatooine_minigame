#version 410 core

layout(location = 0) in vec3 poz;
layout(location = 1) in vec2 uv;
layout(location = 2) in vec4 culoare;
layout(location = 3) in float fel;

uniform mat4 vedereProiectie;

out vec2 fUv;
out vec4 fCuloare;
flat out int fFel;

void main() {
	fUv = uv;
	fCuloare = culoare;
	fFel = int(fel + 0.5);
	gl_Position = vedereProiectie * vec4(poz, 1.0);
}
