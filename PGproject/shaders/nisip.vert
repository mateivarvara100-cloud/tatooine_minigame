#version 410 core

uniform mat4 vedere;
uniform mat4 proiectie;
uniform vec3 camera;
uniform vec3 drum;
uniform vec3 viteza;
uniform float tarie;
uniform float timp;
uniform int nori;

out vec2 fUv;
out float fAlfa;
flat out float fSamanta;

const vec2 COLTURI[6] = vec2[](vec2(-1, -1), vec2(1, -1), vec2(1, 1), vec2(-1, -1), vec2(1, 1), vec2(-1, 1));

vec3 aleator(float n) {
	return fract(sin(vec3(n * 12.9898, n * 78.233, n * 37.719) + vec3(1.0, 5.0, 9.0)) * vec3(43758.5453, 22578.1459, 19642.3490));
}

void main() {
	vec3 a = aleator(float(gl_InstanceID) + 1.0), b = aleator(float(gl_InstanceID) + 7919.0);
	vec2 colt = COLTURI[gl_VertexID];
	vec3 cutie = nori == 1 ? vec3(190.0, 44.0, 190.0) : vec3(56.0, 24.0, 56.0);
	float ritm = nori == 1 ? 0.45 + 0.35 * b.x : 0.75 + 0.5 * b.x;
	vec3 loc = a * cutie + drum * ritm;
	loc += vec3(sin(timp * (1.0 + b.y) + a.z * 40.0), 0.8 * sin(timp * (1.3 + b.z) + a.x * 40.0), cos(timp * (1.1 + b.x) + a.y * 40.0)) * (nori == 1 ? 3.0 : 0.9);
	vec3 fata = mod(loc - camera, cutie) - cutie * 0.5;
	vec3 mijloc = camera + fata;
	float departe = length(fata);
	vec3 dreapta = vec3(vedere[0][0], vedere[1][0], vedere[2][0]), sus = vec3(vedere[0][1], vedere[1][1], vedere[2][1]);
	vec3 poz;
	if (nori == 1) {
		float marime = 11.0 + 13.0 * b.y;
		float rotire = 6.2832 * b.z + timp * (b.x - 0.5) * 0.4;
		vec2 r = vec2(colt.x * cos(rotire) - colt.y * sin(rotire), colt.x * sin(rotire) + colt.y * cos(rotire));
		poz = mijloc + (dreapta * r.x + sus * r.y * 0.6) * marime;
		fAlfa = 0.17 * tarie * smoothstep(9.0, 30.0, departe) * (1.0 - smoothstep(66.0, 94.0, max(abs(fata.x), abs(fata.z))));
	}
	else {
		vec3 lung = normalize(viteza + vec3(0.0, 7.0 * (a.y - 0.5), 0.0) + 0.001) * (0.22 + 0.60 * b.y);
		vec3 lat = cross(lung, normalize(fata));
		lat = normalize(lat + 0.0001) * (0.008 + 0.016 * b.z);
		poz = mijloc + lung * colt.y + lat * colt.x;
		fAlfa = 0.75 * tarie * smoothstep(1.2, 3.5, departe) * (1.0 - smoothstep(17.0, 27.0, max(abs(fata.x), abs(fata.z))));
	}
	fUv = colt;
	fSamanta = b.x * 50.0;
	gl_Position = proiectie * vedere * vec4(poz, 1.0);
}
