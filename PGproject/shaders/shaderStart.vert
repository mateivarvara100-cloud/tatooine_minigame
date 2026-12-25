#version 410 core

layout(location = 0) in vec3 vertexPosition;
layout(location = 1) in vec3 vertexNormal;
layout(location = 2) in vec2 textcoord;

out vec3 fPos;          // pozitia in lume
out vec3 fNormal;       // normala in lume
out vec2 passTexture;
out vec4 fPosLumina0;   // pozitia vazuta din lumina lunii: harta de umbre apropiata
out vec4 fPosLumina1;   // si harta mare

layout(location = 3) in vec4 skin; // doi indici, ponderea primului os si indicator de animatie
uniform mat4 oase[10];
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 lightSpace0;       // proiectia * view-ul lunii (harta apropiata)
uniform mat4 lightSpace1;       // (harta mare)

void main() {
    mat4 transform = model;
    if (skin.w > 0.5)
        transform = model * (skin.z * oase[int(skin.x)] + (1.0 - skin.z) * oase[int(skin.y)]);
    vec4 pozLume = transform * vec4(vertexPosition, 1.0);
    fPos = pozLume.xyz;
    fNormal = mat3(transform) * vertexNormal;
    passTexture = textcoord;
    fPosLumina0 = lightSpace0 * pozLume;
    fPosLumina1 = lightSpace1 * pozLume;
    gl_Position = projection * view * pozLume;
}
