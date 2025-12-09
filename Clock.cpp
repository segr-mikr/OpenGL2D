#include "Clock.h"
#include <GLFW/glfw3.h>
#include <cstdlib>

Clock::Clock() {
	hours = rand() % 24;
	minutes = rand() % 60;
	seconds = rand() % 60;
	lastUpdate = (float)glfwGetTime();

	for (int i = 0; i <= 9; i++) {
		digits.push_back(new Digit(("Resources/digit_" + std::to_string(i) + ".png").c_str(), Vec2(0.2f, 0.3f)));
	}
}

Clock::~Clock() {
	for (Digit* d : digits) delete d;
}

void Clock::update() {
	float currentTime = (float)glfwGetTime();
	if (currentTime - lastUpdate >= 1.0f) {
		seconds++;
		if (seconds >= 60) { seconds = 0; minutes++; }
		if (minutes >= 60) { minutes = 0; hours++; }
		if (hours >= 24) { hours = 0; }
		lastUpdate = currentTime;
	}
}

void Clock::draw(unsigned int shader) {
	float xStart = -0.67f;
	float yPos = 0.0f;
	float spacing = 0.22f;

	int nums[6] = {
		hours / 10, hours % 10,
		minutes / 10, minutes % 10,
		seconds / 10, seconds % 10
	};

	for (int i = 0; i < 6; i++) {
		float x = xStart + i * spacing;
		//extra gap between hours/minutes and minutes/seconds
		if (i == 2 || i == 4) x += 0.07f;
		digits[nums[i]]->draw(shader, Vec2(x, yPos));
	}
}