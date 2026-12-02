#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen.
brain  Brain;

//The motor constructor takes motors as (port, ratio, reversed), so for example
//motor LeftFront = motor(PORT1, ratio6_1, false);

//Add your devices below, and don't forget to do the same in robot-config.h:
vex::motor FLmotor = motor(PORT1,ratio6_1, true);
vex::motor FRmotor = motor(PORT8,ratio6_1, false);
vex::motor BLmotor = motor(PORT7,ratio6_1, true);
vex::motor BRmotor = motor(PORT2,ratio6_1, false);

//CHANGE LATER
vex::motor elevatorL = motor(PORT9,ratio6_1,false);
vex::motor elevatorR = motor(PORT3,ratio6_1,true);
vex::motor_group elevator = vex::motor_group(elevatorL, elevatorR);
vex::motor claw = motor(PORT11, ratio6_1, false);


vex::motor toggle = motor(PORT4,ratio6_1, false);
vex::controller master = controller();

vex::inertial imu = inertial(PORT20);

// AI Vision colors for the field toggles: (id, red, green, blue, hue range, saturation range).
// These are starting values, tune them with the AI Vision Utility on the real field.
// The ranges are wide on purpose so the sensor finds something; narrow them after tuning.
vex::aivision::colordesc TOGGLE_RED(3, 207, 19, 25, 25, 0.5);
vex::aivision::colordesc TOGGLE_BLUE(2, 20, 70, 180, 25, 0.5);
vex::aivision::colordesc TOGGLE_YELLOW(1, 230, 200, 30, 25, 0.5);
vex::aivision toggleVision =vex::aivision(PORT5, TOGGLE_RED, TOGGLE_BLUE, TOGGLE_YELLOW);
void vexcodeInit( void ) {
  // The colors passed to the constructor are sent before the sensor has
  // finished starting up, so send them again now that the program is running.
  wait(500, msec);
  toggleVision.modelDetection(false);
  toggleVision.colorDetection(true);
  toggleVision.set(TOGGLE_RED);
  toggleVision.set(TOGGLE_BLUE);
  toggleVision.set(TOGGLE_YELLOW);
}