#pragma once
#include <GL/glew.h>
#include "Header/Util.h"

class Digit {
public:
	unsigned int textureID;
	Vec2 size;

	unsigned int VAO, VBO;

	Digit(const char* texturePath, Vec2 sz);
	~Digit();

	void draw(unsigned int shader, Vec2 pos);
};