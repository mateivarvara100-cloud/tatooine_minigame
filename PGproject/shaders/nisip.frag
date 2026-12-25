#version 410 core

in vec2 fUv;
in float fAlfa;
flat in float fSamanta;

uniform vec3 culoare;
uniform int nori;

out vec4 iesire;

float zgomot(vec2 p) {
	vec2 i = floor(p), f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	vec4 h = fract(sin(vec4(dot(i, vec2(127.1, 311.7)), dot(i + vec2(1, 0), vec2(127.1, 311.7)),
		dot(i + vec2(0, 1), vec2(127.1, 311.7)), dot(i + vec2(1, 1), vec2(127.1, 311.7)))) * 43758.5453);
	return mix(mix(h.x, h.y, f.x), mix(h.z, h.w, f.x), f.y);
}

void main() {
	float a;
	if (nori == 1) {
		float n = zgomot(fUv * 1.7 + fSamanta) * 0.65 + zgomot(fUv * 4.3 - fSamanta) * 0.35;
		a = fAlfa * smoothstep(1.0, 0.15, length(fUv) + (0.5 - n) * 0.8);
		iesire = vec4(culoare * (0.85 + 0.4 * n) * a, a);
	}
	else {
		a = fAlfa * (1.0 - fUv.x * fUv.x) * (1.0 - fUv.y * fUv.y);
		iesire = vec4(culoare * 1.5 * a, a);
	}
	if (a < 0.002) discard;
}
