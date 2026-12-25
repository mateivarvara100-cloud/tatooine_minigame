#version 410 core

uniform mat4 vedere;
uniform mat4 proiectie;
uniform vec3 colt0;
uniform vec3 colt1;

out vec3 loc;

const vec2 COLTURI[6] = vec2[](vec2(0, 0), vec2(1, 0), vec2(1, 1), vec2(0, 0), vec2(1, 1), vec2(0, 1));

void main() {
	vec2 c = COLTURI[gl_VertexID];
	loc = vec3(colt0.x, mix(colt0.y, colt1.y, c.y), mix(colt0.z, colt1.z, c.x));
	gl_Position = proiectie * vedere * vec4(loc, 1.0);
}
