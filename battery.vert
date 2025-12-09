#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aLocal;

uniform vec2 uPos;
uniform vec2 uSize;

out vec2 vLocal;

void main() {
    //scaling than translating
    vec2 scaled = aPos * uSize;
    vec2 world = scaled + uPos;
    gl_Position = vec4(world, 0.0, 1.0);

    //coordinate for clipping
    vLocal = aLocal;
}
