#include "Battery.h"
#include <algorithm>
#include <iostream>
#include "Digit.h"

Battery::Battery(Vec2 p, Vec2 s)
    : pos(p), size(s), quadVAO(0), quadVBO(0),
    outlineVAO(0), outlineVBO(0),
    percent(100.0f), lastTickTime(0.0), outlineReady(false)
{

    for (int i = 0; i <= 9; i++) {
        digits.push_back(new Digit(("Resources/digit_" + std::to_string(i) + ".png").c_str(), Vec2(0.08f, 0.15f)));
    }

    //x, y coordinates with coordinates for clipping
    float quad[] = {
       -0.5f, -0.5f,    0.0f,  0.0f,
        0.5f, -0.5f,    1.0f,  0.0f,
        0.5f,  0.5f,    1.0f,  1.0f,
       -0.5f, -0.5f,    0.0f,  0.0f,
        0.5f,  0.5f,    1.0f,  1.0f,
       -0.5f,  0.5f,    0.0f,  1.0f
    };

    glGenVertexArrays(1, &quadVAO);
    glGenBuffers(1, &quadVBO);

    glBindVertexArray(quadVAO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    //creating outlines
    glGenVertexArrays(1, &outlineVAO);
    glGenBuffers(1, &outlineVBO);

    //initializing time for counting
    lastTickTime = glfwGetTime();

    rebuildOutline();
}

Battery::~Battery()
{
    if (quadVBO) glDeleteBuffers(1, &quadVBO);
    if (quadVAO) glDeleteVertexArrays(1, &quadVAO);
    if (outlineVBO) glDeleteBuffers(1, &outlineVBO);
    if (outlineVAO) glDeleteVertexArrays(1, &outlineVAO);
}

void Battery::setPercent(float p) {
    if (p < 0.0f) p = 0.0f;
    if (p > 100.0f) p = 100.0f;
    percent = p;
}

void Battery::update(double now) {
    if (now - lastTickTime >= 10.0) {
        this->setPercent(percent - 1.0f);
        lastTickTime = now;
    }
}

void Battery::rebuildOutline() {
    float outlineVerts[] = {
       -0.5f, -0.5f,
        0.5f, -0.5f,
        0.5f,  0.5f,
       -0.5f,  0.5f,

       -0.55f, -0.225f,   //left bottom
       -0.55f,  0.225f,   //left top
       -0.5f,  0.225f,    //right top
       -0.5f, -0.225f,    //right bottom
    };

    glBindVertexArray(outlineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, outlineVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(outlineVerts), outlineVerts, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    outlineReady = true;
}

void Battery::draw(unsigned int fillShader, unsigned int outlineShader, unsigned int digitShader)
{
    drawBattery(fillShader, outlineShader);
    drawDigits(digitShader);
}

void Battery::drawBattery(unsigned int fillShader, unsigned int outlineShader)
{
    //drawing fill
    glUseProgram(fillShader);
    glUniform2f(glGetUniformLocation(fillShader, "uPos"), pos.x, pos.y);
    glUniform2f(glGetUniformLocation(fillShader, "uSize"), size.x, size.y);
    glUniform1f(glGetUniformLocation(fillShader, "uPercent"), percent / 100.0f);

    glBindVertexArray(quadVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);

    //drawing outline
    glUseProgram(outlineShader);
    glUniform2f(glGetUniformLocation(outlineShader, "uPos"), pos.x, pos.y);
    glUniform2f(glGetUniformLocation(outlineShader, "uSize"), size.x, size.y);
    glUniform4f(glGetUniformLocation(outlineShader, "uColor"), 0.0f, 0.0f, 0.0f, 1.0f);

    glBindVertexArray(outlineVAO);
    //main rectangle
    glDrawArrays(GL_LINE_LOOP, 0, 4);
    //tip
    glDrawArrays(GL_LINE_LOOP, 4, 4);
    glBindVertexArray(0);
}

void Battery::drawDigits(unsigned int digitShader)
{
    int b1 = int(percent) / 100;
    int b2 = (int(percent) % 100) / 10;
    int b3 = int(percent) % 10;

    float xStart = pos.x - 0.1f;
    float yPos = pos.y + size.y * 0.6f + 0.1f;
    float spacing = 0.09f;

    digits[b1]->draw(digitShader, Vec2(xStart, yPos));
    digits[b2]->draw(digitShader, Vec2(xStart + spacing, yPos));
    digits[b3]->draw(digitShader, Vec2(xStart + spacing * 2, yPos));
}