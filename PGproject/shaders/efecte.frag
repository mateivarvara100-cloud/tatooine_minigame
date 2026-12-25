#version 410 core

in vec2 fUv;
in vec4 fCuloare;
flat in int fFel;
in float fCeata;

out vec4 iesire;

const int STRALUCIRE = 0, DARA = 1, FUM = 2, INEL = 3, URMA = 4, CON = 5;

float zgomot(vec2 p) {
	vec2 i = floor(p), f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	vec4 h = fract(sin(vec4(dot(i, vec2(127.1, 311.7)), dot(i + vec2(1, 0), vec2(127.1, 311.7)),
		dot(i + vec2(0, 1), vec2(127.1, 311.7)), dot(i + vec2(1, 1), vec2(127.1, 311.7)))) * 43758.5453);
	return mix(mix(h.x, h.y, f.x), mix(h.z, h.w, f.x), f.y);
}

void main() {
	float r = length(fUv);
	if (fFel == STRALUCIRE) {
		float a = max(0.0, 1.0 - r);
		iesire = vec4(fCuloare.rgb * fCuloare.a * a * a * 1.8, 0.0);
	}
	else if (fFel == DARA) {
		float lat = max(0.0, 1.0 - fUv.x * fUv.x), lung = 1.0 - smoothstep(0.75, 1.0, abs(fUv.y));
		iesire = vec4(fCuloare.rgb * fCuloare.a * lat * lat * lung * 2.6, 0.0);
	}
	else if (fFel == FUM) {
		float n = zgomot(fUv * 2.3 + fCuloare.rg * 37.0) * 0.6 + zgomot(fUv * 5.1 + 9.0) * 0.4;
		float a = fCuloare.a * smoothstep(1.0, 0.25, r + (0.5 - n) * 0.7);
		iesire = vec4(fCuloare.rgb * a, a);
	}
	else if (fFel == INEL) {
		float a = smoothstep(0.72, 0.92, r) * (1.0 - smoothstep(0.92, 1.0, r));
		iesire = vec4(fCuloare.rgb * fCuloare.a * a, 0.0);
	}
	else if (fFel == URMA) {
		float n = zgomot(fUv * 4.0) * 0.35;
		float a = fCuloare.a * smoothstep(1.0, 0.35, r + n);
		float jar = fCuloare.r * smoothstep(0.55, 0.0, r + n * 0.5);
		iesire = vec4(vec3(0.02, 0.015, 0.01) * a + vec3(1.0, 0.42, 0.10) * jar, a);
	}
	else {
		float a = fCuloare.a * pow(1.0 - fUv.y, 1.6);
		iesire = vec4(fCuloare.rgb * a, 0.0);
	}
	iesire *= fCeata;
	if (iesire.a <= 0.002 && max(iesire.r, max(iesire.g, iesire.b)) <= 0.002) discard;
}
