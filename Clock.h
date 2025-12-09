#pragma once
#include <vector>
#include "Digit.h"

class Clock {
public:
	int hours;
	int minutes;
	int seconds;

	float lastUpdate;

	std::vector<Digit*> digits;

	Clock();
	~Clock();

	void update();
	void draw(unsigned int shader);
};