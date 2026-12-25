#version 410 core

in vec2 uv;
out vec4 iesire;

uniform sampler2D imagine;
uniform int prima;

vec3 culoare(vec2 pas) {
	vec3 c = texture(imagine, uv + pas / vec2(textureSize(imagine, 0))).rgb;
	if (prima == 0) return c;
	c = clamp(c, 0.0, 12.0);
	float m = max(c.r, max(c.g, c.b));
	return c * max(m - 1.02, 0.0) / max(m, 0.0001) / (1.0 + 0.12 * m);
}

void main() {
	vec3 mijloc = culoare(vec2(-1, -1)) + culoare(vec2(1, -1)) + culoare(vec2(-1, 1)) + culoare(vec2(1, 1));
	vec3 margini = culoare(vec2(-2, -2)) + culoare(vec2(2, -2)) + culoare(vec2(-2, 2)) + culoare(vec2(2, 2));
	vec3 laturi = culoare(vec2(-2, 0)) + culoare(vec2(2, 0)) + culoare(vec2(0, -2)) + culoare(vec2(0, 2));
	iesire = vec4(mijloc * 0.125 + margini * 0.03125 + laturi * 0.0625 + culoare(vec2(0)) * 0.125, 1.0);
}
