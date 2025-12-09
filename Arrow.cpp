#include "Arrow.h"
#include <iostream>

Arrow::Arrow(const char* texturePath, Vec2 position, Vec2 sz, bool right)
{
	textureID = loadImageToTexture(texturePath);
	pos = position;
	size = sz;
	pointingRight = right;
	setupMesh();
}

Arrow::~Arrow() {
	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
}

void Arrow::setupMesh() {
    float vertices[] = {
        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,

        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.0f, 1.0f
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

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Arrow::draw(unsigned int shader)
{
    glUseProgram(shader);

    glUniform2f(glGetUniformLocation(shader, "uPos"), pos.x, pos.y);
    glUniform2f(glGetUniformLocation(shader, "uSize"), size.x, size.y);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glUniform1i(glGetUniformLocation(shader, "tex"), 0);

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

bool Arrow::isClicked(double mouseX, double mouseY, int windowWidth, int windowHeight)
{
	//convert mouse to NDC (-1 to 1)
	float x = (float)((mouseX / windowWidth) * 2.0 - 1.0);
	float y = (float)(1.0 - (mouseY / windowHeight) * 2.0);

	float left = pos.x - size.x * 0.5f;
	float right = pos.x + size.x * 0.5f;
	float bottom = pos.y - size.y * 0.5f;
	float top = pos.y + size.y * 0.5f;

	return (x >= left && x <= right && y >= bottom && y <= top);
}