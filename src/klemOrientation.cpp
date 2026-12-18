#include "main.h"
#include "robotConfig.h"
#include "klemOrientation.h"
#include <algorithm>
#include <cmath>

// Each B press goes to the next one: 0 -> ( 331 ~ 332.5 ) -> 602.5 -> 0 -> ...
static const double klemPositions[] = {332, 602.5, 10.0};
static const double klemTolerance   = 2.0;    // degrees, must be well above the sensor's ~0.09 deg resolution
static const double klemKp          = 0.5;    // rpm per degree of error
static const double klemMaxVelocity = 200.0;  // rpm
static const double klemMinVelocity = 5.0;    // rpm, only used while outside the tolerance
static int    klemIndex  = 0;
static double klemTarget = 0.0;
static const double degreeError = 1;   // Error considered negligible for the klem orientation in degrees

void klemReset() {
    klem_rotation.reset_position();
    Klem.set_brake_mode(pros::MotorBrake::hold);
    klemIndex  = 0;
    klemTarget = 0.0;
}

void klemTick(bool bPressed) {
    if (bPressed) {
        klemTarget = klemPositions[klemIndex];
        klemIndex  = (klemIndex + 1) % 3;
    }

    int32_t raw = klem_rotation.get_position();   // centidegrees
    if (raw == PROS_ERR) {                        // sensor unplugged: don't drive blind
        Klem.move_velocity(0);
        return;
    }


    double error = klemTarget - (raw / 100.0) * degreeError;      // degrees
    if (std::fabs(error) > klemTolerance) {
        double v = std::clamp(error * klemKp, -klemMaxVelocity, klemMaxVelocity);
        if (std::fabs(v) < klemMinVelocity) v = (v > 0) ? klemMinVelocity : -klemMinVelocity;
        Klem.move_velocity((int)v);
    } else {
        Klem.move_velocity(0);                    // brake mode hold keeps it there
    }
}