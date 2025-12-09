#version 330 core
layout(location = 0) in vec2 aPos;
layout(location = 1) in vec2 aTex;

uniform vec2 uPos;
uniform vec2 uSize;
uniform float uBPM;     //used for compression
uniform float uOffset;  //horizontal scroll offset

out vec2 vTex;

void main() {
    vec2 world = aPos * uSize + uPos;

    gl_Position = vec4(world, 0.0, 1.0);

    float texScale = uBPM / 60;

    vTex = vec2(aTex.x * texScale + uOffset, aTex.y);
}