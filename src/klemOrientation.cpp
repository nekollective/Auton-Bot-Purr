#include "main.h"
#include "robotConfig.h"
#include "klemOrientation.h"
#include <algorithm>
#include <cmath>

// Each B press goes to the next one: 0 -> ( 331.5 ~ 332.5 ) -> 602.5 -> 0 -> ...
static const double klemPositions[] = {332, 602.5, 10.0};
static const double klemTolerance   = 2.0;    // degrees, must be well above the sensor's ~0.09 deg resolution
static const double klemKp          = 0.5;    // rpm per degree of error
static const double klemMaxVelocity = 200.0;  // rpm
static const double klemMinVelocity = 5.0;    // rpm, only used while outside the tolerance
static int    klemIndex  = 0;       // which position in the klemPositions array is the current target
static double klemTarget = 0.0;     // the target position in degrees, updated when the B button is pressed
static const double degreeError = 1;   // Error considered negligible for the klem orientation in degrees

void klemReset() {      // call once in initialize()
    klem_rotation.reset_position();     // reset the rotation sensor to ~0
    Klem.set_brake_mode(pros::MotorBrake::hold);    // set the klem motor to hold mode so it maintains its position when not moving
    klemIndex  = 0;                                 // reset the index to the first position
    klemTarget = 0.0;                               // reset the target position to 0 degrees
}

void klemTick(bool bPressed) {
    if (bPressed) {                             // if the B button is pressed, cycle to the next position
        klemTarget = klemPositions[klemIndex];  // set the target position
        klemIndex  = (klemIndex + 1) % 3;       // cycle through the three positions
    }

    int32_t raw = klem_rotation.get_position();   // centidegrees
    if (raw == PROS_ERR) {                        // sensor plugged?: don't drive blind
        Klem.move_velocity(0);
        return;
    }


    double error = klemTarget - (raw / 100.0) * degreeError;      // degrees, sensor measures in centidegrees
    if (std::fabs(error) > klemTolerance) {                       // error is outside the tolerance, drive the klem to the target position
        double v = std::clamp(error * klemKp, -klemMaxVelocity, klemMaxVelocity);               // rpm within the max velocity range
        if (std::fabs(v) < klemMinVelocity) v = (v > 0) ? klemMinVelocity : -klemMinVelocity;   // ensure a minimum velocity
        Klem.move_velocity((int)v);                       c       // drive the klem to the target position 
    } else {
        Klem.move_velocity(0);                                  // brake mode hold keeps it there
    }
}