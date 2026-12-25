#version 410 core

in vec2 uv;
out vec4 iesire;

uniform sampler2D imagine;
uniform sampler2D stralucire;
uniform float tarie;
uniform float unda;
uniform float aspect;

void main() {
	vec2 loc = uv;
	float front = 0.0;
	if (unda < 1.0) {
		vec2 d = (uv - vec2(0.5, 0.42)) * vec2(aspect, 1.0);
		float r = length(d), raza = 1.35 * sqrt(unda);
		front = exp(-pow((r - raza) * 7.0, 2.0)) * (1.0 - unda);
		loc -= d / max(r, 0.001) * front * 0.055 / vec2(aspect, 1.0);
	}
	vec3 c = max(texture(imagine, loc).rgb, 0.0) + texture(stralucire, loc).rgb * tarie;
	c += vec3(0.10, 0.15, 0.24) * front;
	vec3 aprinsa = 0.8 + 0.2 * (1.0 - exp(-(c - 0.8) / 0.2));
	c = mix(c, aprinsa, step(0.8, c));
	float granulatie = fract(sin(dot(gl_FragCoord.xy, vec2(12.9898, 78.233))) * 43758.5453) - 0.5;
	iesire = vec4(c + granulatie / 255.0, 1.0);
}
