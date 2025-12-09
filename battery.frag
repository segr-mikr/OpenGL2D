#version 330 core
in vec2 vLocal;
out vec4 FragColor;

uniform float uPercent;

void main() {
    //is it left or right from the percentage
    float visibleLeft = 1.0 - uPercent;
    if (vLocal.x < visibleLeft) {
        discard;
    }

    //choosing color based on percentage
    if (uPercent > 0.20) {
        FragColor = vec4(0.0, 1.0, 0.0, 1.0);
    } else if (uPercent > 0.10) {
        FragColor = vec4(1.0, 1.0, 0.0, 1.0);
    } else {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0);
    }
}