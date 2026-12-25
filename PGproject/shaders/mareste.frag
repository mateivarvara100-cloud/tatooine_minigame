#version 410 core

in vec2 uv;
out vec4 iesire;

uniform sampler2D imagine;

void main() {
	vec2 p = 1.0 / vec2(textureSize(imagine, 0));
	vec3 c = texture(imagine, uv).rgb * 4.0;
	c += (texture(imagine, uv + vec2(p.x, 0)).rgb + texture(imagine, uv - vec2(p.x, 0)).rgb + texture(imagine, uv + vec2(0, p.y)).rgb + texture(imagine, uv - vec2(0, p.y)).rgb) * 2.0;
	c += texture(imagine, uv + p).rgb + texture(imagine, uv - p).rgb + texture(imagine, uv + vec2(p.x, -p.y)).rgb + texture(imagine, uv + vec2(-p.x, p.y)).rgb;
	iesire = vec4(c / 16.0, 1.0);
}
