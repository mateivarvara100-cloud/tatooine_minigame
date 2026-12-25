#version 410 core

in vec3 fPos;

uniform int usaClip;
uniform mat4 usaInv;

void main() {
    if (usaClip == 1) {
        vec3 l = (usaInv * vec4(fPos, 1.0)).xyz;
        if (abs(l.x) > 0.5) discard;
    }
    // adancimea se scrie automat
}
