#version 330 core
layout(location = 0) in vec2 aPos;

uniform vec2 uPos;
uniform vec2 uSize;

void main() {
    //scale to battery size
    vec2 world = aPos * uSize + uPos;
    gl_Position = vec4(world, 0.0, 1.0);
}