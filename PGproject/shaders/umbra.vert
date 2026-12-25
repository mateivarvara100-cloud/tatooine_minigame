#version 410 core
// harta de umbre: doar adancimea, vazuta din lumina lunii

layout(location = 0) in vec3 vertexPosition;

layout(location = 3) in vec4 skin; // doi indici, ponderea primului os si indicator de animatie
uniform mat4 oase[10];
uniform mat4 model;
uniform mat4 lightSpace;

out vec3 fPos;

void main() {
    mat4 transform = model;
    if (skin.w > 0.5)
        transform = model * (skin.z * oase[int(skin.x)] + (1.0 - skin.z) * oase[int(skin.y)]);
    vec4 w = transform * vec4(vertexPosition, 1.0);
    fPos = w.xyz;
    gl_Position = lightSpace * w;
}
