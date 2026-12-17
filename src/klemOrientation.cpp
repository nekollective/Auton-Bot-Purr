#include "main.h"
#include "robotConfig.h"
#include "klem.h"
#include <cmath>

void klemReset() {
	klem.reset_position();
}

void klemTick(bool bPressed) {
	// Steps in sensor units: 0 -> 330 (forward), 330 -> 685 "325" (forward), 685 -> 0 (reverse)
	static const double steps[] = {330.0, 355.0, -685.0};
	static int index = 0;
	static double target = 0.0;

	if (bPressed) {
		target += steps[index];
		index = (index + 1) % 3;
	}

	double error = target - klem.get_position();
	if (std::fabs(error) > 2) {
		int v = error * 8;
		if (v > 600) v = 600;
		if (v < -600) v = -600;
		Klem.move_velocity(v);
	} else {
		Klem.move_velocity(0);
	}
}