#include "ECGScreen.h"
#include <cstdlib>
#include <iostream>

ECGScreen::ECGScreen(const char* ecgImagePath, unsigned int digitSh, unsigned int ecgSh, unsigned int warningShader, Vec2 pos, Vec2 size)
    : digitShader(digitSh), ecgShader(ecgSh), warningShader(warningShader),
    ecgPos(pos), ecgSize(size), bpm(70.0f), offset(0.0f), showWarning(false) {

    for (int i = 0; i <= 9; i++) {
        digits.push_back(new Digit(("Resources/digit_" + std::to_string(i) + ".png").c_str(), Vec2(0.08f, 0.15f)));
    }

    loadECGTexture(ecgImagePath);
    setupECGQuad();
    warningTextureID = loadImageToTexture("Resources/warning.png");
    setupWarningQuad();
}

void ECGScreen::loadECGTexture(const char* path)
{
    ecgTexture = loadImageToTexture(path);

    /*glBindTexture(GL_TEXTURE_2D, ecgTexture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);*/
}

ECGScreen::~ECGScreen() {
    for (Digit* d : digits) delete d;

    if (VBO) glDeleteBuffers(1, &VBO);
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (ecgTexture) glDeleteTextures(1, &ecgTexture);
}

void ECGScreen::setupECGQuad() {
    float vertices[] = {
        -0.5f, -0.5f, 0.0f, 0.0f,
         0.5f, -0.5f, 1.0f, 0.0f,
         0.5f,  0.5f, 1.0f, 1.0f,

        -0.5f, -0.5f, 0.0f, 0.0f,
         0.5f,  0.5f, 1.0f, 1.0f,
        -0.5f,  0.5f, 0.0f, 1.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void ECGScreen::setupWarningQuad()
{
    float vertices[] = {
        -1.0f, -1.0f, 0,0,  1.0f, -1.0f,1,0,  1.0f, 1.0f,1,1,
        -1.0f, -1.0f, 0,0,  1.0f,  1.0f,1,1, -1.0f, 1.0f,0,1
    };

    glGenVertexArrays(1, &warnVAO);
    glGenBuffers(1, &warnVBO);

    glBindVertexArray(warnVAO);
    glBindBuffer(GL_ARRAY_BUFFER, warnVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

float targetBPM = 70.0f;

void ECGScreen::update(float deltaTime, bool running) {
    if (running) {
        bpm += deltaTime * 10.0f;
    }
    else {
        if (fabs(bpm - targetBPM) < 0.1f) {
            targetBPM = 60.0f + rand() % 21; //new target 60..80
        }
        //smoothly move toward target
        float speed = 2.5f;
        bpm += (targetBPM - bpm) * deltaTime * speed;
    }

    if (bpm > 200.0f)
        showWarning = true;
    else
        showWarning = false;

    offset += deltaTime * 0.5f;
    if (offset > 1.0f)
        offset -= 1.0f;
}

void ECGScreen::draw() {
    if (showWarning) {
        drawWarning();
    }
    else {
        drawECG();
        drawBPM();
    }
}

void ECGScreen::drawECG() {
    glUseProgram(ecgShader);
    glUniform2f(glGetUniformLocation(ecgShader, "uPos"), ecgPos.x, ecgPos.y);
    glUniform2f(glGetUniformLocation(ecgShader, "uSize"), ecgSize.x, ecgSize.y);
    glUniform1f(glGetUniformLocation(ecgShader, "uBPM"), bpm);
    glUniform1f(glGetUniformLocation(ecgShader, "uOffset"), offset);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, ecgTexture);
    glUniform1i(glGetUniformLocation(ecgShader, "tex"), 0);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void ECGScreen::drawBPM() {
    int b1 = int(bpm) / 100;
    int b2 = (int(bpm) % 100) / 10;
    int b3 = int(bpm) % 10;

    float xStart = ecgPos.x - 0.1f;
    float yPos = ecgPos.y + ecgSize.y * 0.6f;
    float spacing = 0.09f;

    digits[b1]->draw(digitShader, Vec2(xStart, yPos));
    digits[b2]->draw(digitShader, Vec2(xStart + spacing, yPos));
    digits[b3]->draw(digitShader, Vec2(xStart + spacing * 2, yPos));
}

void ECGScreen::drawWarning()
{
    glUseProgram(warningShader);
    glUniform2f(glGetUniformLocation(warningShader, "uPos"), 0.0f, 0.0f);
    glUniform2f(glGetUniformLocation(warningShader, "uSize"), 1.0f, 1.0f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, warningTextureID);
    glUniform1i(glGetUniformLocation(warningShader, "uTexture"), 0);

    glBindVertexArray(warnVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}