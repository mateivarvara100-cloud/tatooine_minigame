#version 410 core

in vec2 uv;
out vec4 iesire;

uniform sampler2D imagine;
uniform sampler2D stralucire;
uniform float tarie;

void main() {
	vec3 c = max(texture(imagine, uv).rgb, 0.0) + texture(stralucire, uv).rgb * tarie;
	vec3 aprinsa = 0.8 + 0.2 * (1.0 - exp(-(c - 0.8) / 0.2));
	c = mix(c, aprinsa, step(0.8, c));
	float granulatie = fract(sin(dot(gl_FragCoord.xy, vec2(12.9898, 78.233))) * 43758.5453) - 0.5;
	iesire = vec4(c + granulatie / 255.0, 1.0);
}
