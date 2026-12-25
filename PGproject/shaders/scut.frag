#version 410 core

in vec3 loc;
out vec4 iesire;

uniform vec3 camera;
uniform vec3 colt0;
uniform vec3 colt1;
uniform float intreg;
uniform float cazut;
uniform float palpaire;
uniform float timp;
uniform vec4 lovituri[12];

float hexagon(vec2 p) {
	p = abs(p);
	return max(dot(p, vec2(0.5, 0.8660254)), p.x);
}

vec3 celula(vec2 p) {
	const vec2 r = vec2(1.0, 1.7320508), h = r * 0.5;
	vec2 a = mod(p, r) - h, b = mod(p - h, r) - h;
	vec2 g = dot(a, a) < dot(b, b) ? a : b;
	return vec3(0.5 - hexagon(g), p - g);
}

float hazard(vec2 p) { return fract(sin(dot(p, vec2(127.1, 311.7))) * 43758.5453); }

void main() {
	vec2 p = loc.zy;
	vec3 c = celula(p * 0.62);
	float muchie = 1.0 - smoothstep(0.0, 0.05, c.x);
	float zar = hazard(floor(c.yz * 4.0 + 0.5));
	vec2 d = min(p - vec2(colt0.z, colt0.y), vec2(colt1.z, colt1.y) - p);
	float margine = exp(-min(d.x, d.y) * 1.1);

	vec3 plin = vec3(0.16, 0.50, 1.00), gol = vec3(1.00, 0.20, 0.08);
	vec3 culoare = mix(gol, plin, smoothstep(0.15, 0.65, intreg));
	float slab = 1.0 - smoothstep(0.0, 0.35, intreg);
	float tremur = 1.0 - slab * 0.55 * step(0.5, hazard(vec2(floor(timp * 14.0), 3.0)));
	float unda = 0.5 + 0.5 * sin(p.y * 0.55 - timp * 1.7 + sin(p.x * 0.22 + timp * 0.6) * 1.5);

	float a = 0.030 + 0.12 * muchie * (0.35 + 0.65 * unda) + 0.55 * margine + 0.05 * step(0.93, zar) * unda;
	a += palpaire * (0.05 + 0.16 * muchie);
	vec3 plus = vec3(0.0);
	for (int i = 0; i < 12; i++) {
		float t = lovituri[i].z, k = lovituri[i].w;
		if (t > 0.9) continue;
		float r = length(p - lovituri[i].xy), front = t * 15.0 * (0.5 + k);
		float inel = exp(-pow((r - front) * 0.9, 2.0)) * (1.0 - t / 0.9);
		float miez = exp(-r * r * 0.9 / (0.3 + k)) * exp(-t * 7.0);
		plus += (inel * (0.18 + 0.9 * muchie) + miez * 0.6) * (0.35 + k) * mix(culoare, vec3(1.0), 0.35);
	}
	float aproape = smoothstep(0.8, 7.0, distance(camera, loc));
	float stins = cazut <= 0.0 ? 1.0 : step(cazut * 1.05, zar) * (1.0 + 5.0 * exp(-cazut * 9.0));
	iesire = vec4((culoare * a * tremur + plus) * mix(0.25, 1.0, aproape) * stins, 0.0);
}
