#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Header/Util.h"


class Arrow {
public:
	unsigned int textureID;
	Vec2 pos;
	Vec2 size;
	bool pointingRight;

	unsigned int VAO, VBO;

	Arrow(const char* texturePath, Vec2 position, Vec2 size, bool right);
	~Arrow();

	void draw(unsigned int shader);
	bool isClicked(double mouseX, double mouseY, int windowWidth, int windowHeight);

private:
	void setupMesh();
};