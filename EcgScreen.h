#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Header/Util.h"
#include "Digit.h"
#include "Arrow.h"

class ECGScreen {
public:
	ECGScreen(const char* ecgImagePath, unsigned int digitShader, unsigned int ecgShader, unsigned int warningShader, Vec2 pos, Vec2 size);
	~ECGScreen();

	void update(float deltaTime, bool running);
	void draw();
private:
	unsigned int VAO, VBO;
	unsigned int warnVAO, warnVBO;
	unsigned int ecgTexture;
	unsigned int warningTextureID;
	Vec2 ecgPos;
	Vec2 ecgSize;

	//bpm
	std::vector<Digit*> digits;
	unsigned int digitShader;

	unsigned int ecgShader;
	unsigned int warningShader;
	float bpm;
	float offset;
	bool showWarning;

	void loadECGTexture(const char* path);
	void setupWarningQuad();
	void setupECGQuad();
	void drawECG();
	void drawBPM();
	void drawWarning();
};