#include "robotConfig.h"
#include "main.h"
#include "api.h"



void driveTestAuton() {
  chassis.setPose(0, 0, 0);
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false, .maxSpeed = 127, .minspeed = 120}, false);
  chassis.moveToPose(0, 10.5, 0, 2000, {.maxSpeed = 127, .minspeed = 120}, false);
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false, .maxSpeed = 127., .minspeed = 120}, false);
  chassis.moveToPose(0, 10.5, 0, 2000, {.maxSpeed = 127, .minspeed = 120}, false);
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false, .maxSpeed = 127, .minspeed = 120}, false);
}

void printTemp() {
    while (true) {
    pros::lcd::print(0, "L1: %f", pros::c::motor_get_temperature(1));
    pros::lcd::print(1, "L2: %f", pros::c::motor_get_temperature(2));
    pros::lcd::print(2, "L3: %f", pros::c::motor_get_temperature(3));
    pros::lcd::print(3, "R1: %f", pros::c::motor_get_temperature(4));
    pros::lcd::print(4, "R2: %f", pros::c::motor_get_temperature(5));
    pros::lcd::print(5, "R3: %f", pros::c::motor_get_temperature(6));

    pros::delay(500);
    }
}


void skillsPinAuton() {
  chassis.setPose(0, 0, 0);

  // 1: lift the pin up
  KlemToggle1.extend();
  pros::delay(500);

  // 2: intake the pin
  IntakeV.move_velocity(-600);
  Klem.move_velocity(-600);
  pros::delay(1000);
  IntakeV.move_velocity(0);
  Klem.move_velocity(0);

  // 3: drive backwards 10 inches
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false}, false);

  // 4: outtake the pin
  IntakeV.move_velocity(600);
  Klem.move_velocity(600);
  pros::delay(800);
  IntakeV.move_velocity(0);
  Klem.move_velocity(0);
}

void testAuton() {
  chassis.setPose(0, 0, 0);
  
}


void redNear() {
  chassis.setPose(0, 0, 0);
 // 1: hit the yellow bar twice (the robot starts with its front against the bar)
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false, .maxSpeed = 127, .minspeed = 120}, false);
  chassis.moveToPose(0, 10.5, 0, 2000, {.maxSpeed = 127, .minspeed = 120}, false);
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false, .maxSpeed = 127., .minspeed = 120}, false);
  chassis.moveToPose(0, 10.5, 0, 2000, {.maxSpeed = 127, .minspeed = 120}, false);
  chassis.moveToPose(0, -10, 0, 2000, {.forwards = false, .maxSpeed = 127, .minspeed = 120}, false);
  }
  /*  2: to the red goal 
  chassis.moveToPose(11.4, 9.9, 49, 2000);
  chassis.waitUntilDone();
  // (place a piece here later)
 
  //  3: to the yellow peg on the right, then back to the goal 
  chassis.moveToPose(15.8, 31.0, 12, 2000);
  chassis.waitUntilDone();
  // (pick up a piece here later)
 
  chassis.moveToPose(16.6, 22.9, 172, 2000);
  chassis.waitUntilDone();
  // (place a piece here later)
 
  //  4: to the yellow peg below, then back to the goal 
  chassis.moveToPose(33.4, 17.5, 108, 2000);
  chassis.waitUntilDone();
  // (pick up a piece here later)
 
  chassis.moveToPose(25.1, 16.3, 92, 2000);
  chassis.waitUntilDone();
   (place a piece here later)

  //  5: to the red zone in the bottom-left corner 
  chassis.moveToPose(48.0, 1.0, 124, 2000);
  chassis.waitUntilDone(); */
}

void redFar() {}

void blueNear() {}

void blueFar() {}

void skills() {
  chassis.setPose(0, 0, 0);

  chassis.waitUntilDone();
}