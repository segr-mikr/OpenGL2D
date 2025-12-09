#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <string>
int endProgram(std::string message);
unsigned int createShader(const char* vsSource, const char* fsSource);
unsigned loadImageToTexture(const char* filePath);
GLFWcursor* loadImageToCursor(const char* filePath);

struct Vec2 {
	float x, y;
	Vec2() : x(0), y(0) {}
	Vec2(float X, float Y) : x(X), y(Y) {}
};