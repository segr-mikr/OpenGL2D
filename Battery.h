#pragma once
#include <GL/glew.h>
#include <vector>
#include "Header/Util.h"
#include "Digit.h"

class Battery {
public:
	Battery(Vec2 pos, Vec2 size);
	~Battery();

	void update(double now);

	void draw(unsigned int shaderProgram1, unsigned int shaderProgram2, unsigned int digitShader);

	float getPercent() {
		return percent;
	}

	std::vector<Digit*> digits;

	void setPercent(float p);
private:
	Vec2 pos;
	Vec2 size;
	GLuint quadVAO;
	GLuint quadVBO;

	GLuint outlineVAO;
	GLuint outlineVBO;

	float percent;
	double lastTickTime;

	void rebuildOutline();
	bool outlineReady;

	void drawBattery(unsigned int fillShader, unsigned int outlineShader);
	void drawDigits(unsigned int digitShader);
};