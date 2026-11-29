#include "vex.h"
#include "utility.h"
using namespace vex;
competition Competition;

/*---------------------------------------------------------------------------*/
/*                             VEXcode Config                                */
/*                                                                           */
/*  Before you do anything else, start by configuring your motors and        */
/*  sensors. In VEXcode Pro V5, you can do this using the graphical          */
/*  configurer port icon at the top right. In the VSCode extension, you'll   */
/*  need to go to robot-config.cpp and robot-config.h and create the         */
/*  motors yourself by following the style shown. All motors must be         */
/*  properly reversed, meaning the drive should drive forward when all       */
/*  motors spin forward.                                                     */
/*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
/*                             JAR-Template Config                           */
/*                                                                           */
/*  Where all the magic happens. Follow the instructions below to input      */
/*  all the physical constants and values for your robot. You should         */
/*  already have configured your motors.                                     */
/*---------------------------------------------------------------------------*/

Drive chassis(

//Pick your drive setup from the list below:
//ZERO_TRACKER_NO_ODOM
//ZERO_TRACKER_ODOM
//TANK_ONE_FORWARD_ENCODER
//TANK_ONE_FORWARD_ROTATION
//TANK_ONE_SIDEWAYS_ENCODER
//TANK_ONE_SIDEWAYS_ROTATION
//TANK_TWO_ENCODER
//TANK_TWO_ROTATION
//HOLONOMIC_TWO_ENCODER
//HOLONOMIC_TWO_ROTATION
//
//Write it here:
ZERO_TRACKER_ODOM,

//Add the names of your Drive motors into the motor groups below, separated by commas, i.e. motor_group(Motor1,Motor2,Motor3).
//You will input whatever motor names you chose when you configured your robot using the sidebar configurer, they don't have to be "Motor1" and "Motor2".

//Left Motors:
motor_group(FLmotor, BLmotor),

//Right Motors:
motor_group(FRmotor, BRmotor),

//Specify the PORT NUMBER of your inertial sensor, in PORT format (i.e. "PORT1", not simply "1"):
PORT13,

//Input your wheel diameter. (4" omnis are actually closer to 4.125"):
3.25,

//External ratio, must be in decimal, in the format of input teeth/output teeth.
//If your motor has an 84-tooth gear and your wheel has a 60-tooth gear, this value will be 1.4.
//If the motor drives the wheel directly, this value is 1:
0.6,

//Gyro scale, this is what your gyro reads when you spin the robot 360 degrees.
//For most cases 360 will do fine here, but this scale factor can be very helpful when precision is necessary.
360,

/*---------------------------------------------------------------------------*/
/*                                  PAUSE!                                   */
/*                                                                           */
/*  The rest of the drive constructor is for robots using POSITION TRACKING. */
/*  If you are not using position tracking, leave the rest of the values as  */
/*  they are.                                                                */
/*---------------------------------------------------------------------------*/

//If you are using ZERO_TRACKER_ODOM, you ONLY need to adjust the FORWARD TRACKER CENTER DISTANCE.

//FOR HOLONOMIC DRIVES ONLY: Input your drive motors by position. This is only necessary for holonomic drives, otherwise this section can be left alone.
//LF:      //RF:    
PORT1,     PORT9,

//LB:      //RB: 
PORT12,     PORT18,

//If you are using position tracking, this is the Forward Tracker port (the tracker which runs parallel to the direction of the chassis).
//If this is a rotation sensor, enter it in "PORT1" format, inputting the port below.
//If this is an encoder, enter the port as an integer. Triport A will be a "1", Triport B will be a "2", etc.
3,

//Input the Forward Tracker diameter (reverse it to make the direction switch):
2.75,

//Input Forward Tracker center distance (a positive distance corresponds to a tracker on the right side of the robot, negative is left.)
//For a zero tracker tank drive with odom, put the positive distance from the center of the robot to the right side of the drive.
//This distance is in inches:
-2,

//Input the Sideways Tracker Port, following the same steps as the Forward Tracker Port:
//JAR always claims this 3-wire port (and the next one) for an encoder, even with ZERO_TRACKER_ODOM.
//Keep it off port A, which is the claw. 7 = ports G and H, so leave those empty.
7,

//Sideways tracker diameter (reverse to make the direction switch):
-2.75,

//Sideways tracker center distance (positive distance is behind the center of the robot, negative is in front):
5.5

);

int current_auton_selection = 1;
bool auto_started = false;

/**
 * Function before autonomous. It prints the current auton number on the screen
 * and tapping the screen cycles the selected auton by 1. Add anything else you
 * may need, like resetting pneumatic components. You can rename these autons to
 * be more descriptive, if you like.
 */

void pre_auton() {
  // Initializing Robot Configuration. DO NOT REMOVE!
  vexcodeInit();
  default_constants();

  while(!auto_started){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5, 20, "Liver v1.23");
    Brain.Screen.printAt(5, 30, "#P TEST VERSION by github/piguyoverthere");
    Brain.Screen.printAt(5, 40, "Battery Percentage:");
    Brain.Screen.printAt(5, 60, "%d", Brain.Battery.capacity());
    Brain.Screen.printAt(5, 80, "Chassis Heading Reading:");
    Brain.Screen.printAt(5, 100, "%f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5, 120, "Selected Auton:");
    switch(current_auton_selection){
      case 0:
        Brain.Screen.printAt(5, 140, "Auton 1");
        break;
      case 1:
        Brain.Screen.printAt(5, 140, "Auton 2");
        break;
      case 2:
        Brain.Screen.printAt(5, 140, "Auton 3");
        break;
      case 3:
        Brain.Screen.printAt(5, 140, "Auton 4");
        break;
      case 4:
        Brain.Screen.printAt(5, 140, "Auton 5");
        break;
      case 5:
        Brain.Screen.printAt(5, 140, "Auton 6");
        break;
      case 6:
        Brain.Screen.printAt(5, 140, "Auton 7");
        break;
      case 7:
        Brain.Screen.printAt(5, 140, "Auton 8");
        break;
    }
    if(Brain.Screen.pressing()){
      while(Brain.Screen.pressing()) {}
      current_auton_selection ++;
    } else if (current_auton_selection == 8){
      current_auton_selection = 0;
    }
    task::sleep(10);
  }
}
/*tttsmmmiaac
h/
/**
 * Auton function, which runs the selected auton. Case 0 is the default,
 * and will run in the brain screen goes untouched during preauton. Replace
 * drive_test(), for example, with your own auton function you created in
 * autons.cpp and declared in autons.h.
 */

void autonomous(void) {
  auto_started = true;
  switch(current_auton_selection){ 
    case 0: // Auton 1
      drive_test();
      break;
    case 1:         
      threepins();
      break;
    case 2:
      turn_test();
      break;
    case 3:
      swing_test();
      break;
    case 4:
      full_test();
      break;
    case 5:
      odom_test();
      break;
    case 6:
      tank_odom_test();
      break;
    case 7:
      holonomic_odom_test();
      break;
 }
}

/*---------------------------------------------------------------------------*/
/*                                                                           */
/*                              User Control Task                            */
/*                                                                           */
/*  This task is used to control your robot during the user control phase of */
/*  a VEX Competition.                                                       */
/*                                                                           */
/*  You must modify the code to add your own robot specific commands here.   */
/*---------------------------------------------------------------------------*/
void calibrate() {
  imu.calibrate();
}

// Toggle colors in the order they pass the AI Vision sensor when the toggle
// spins forward, by colordesc id (1 = red, 2 = blue, 3 = yellow). The game
// manual doesn't say which way they go, so check on the field: if the
// controller shows "CHECK ORDER" after a B press, swap the last two numbers.
int toggleOrder[3] = {1, 2, 3};
const char *toggleNames[4] = {"NONE", "RED", "BLUE", "YELLOW"};

// Returns the id of the biggest toggle color the AI Vision sensor sees, or 0 for none.
int seenToggleColor() {
  toggleVision.takeSnapshot(aivision::ALL_COLORS);
  int bestId = 0;
  int bestArea = 1000; // ignore small specks of color
  for (int i = 0; i < toggleVision.objectCount; i++) {
    if (toggleVision.objects[i].area > bestArea) {
      bestArea = toggleVision.objects[i].area;
      bestId = toggleVision.objects[i].id;
    }
  }
  return bestId;
}

// Returns the color the toggle should show after one forward step.
int nextToggleColor(int color) {
  for (int i = 0; i < 3; i++) {
    if (toggleOrder[i] == color) {
      return toggleOrder[(i + 1) % 3];
    }
  }
  return 0;
}
void usercontrol(void) {
  // User control code here, inside the loop
  bool motorState = false;
  bool lastL1 = false;

  // Register button callbacks once, before the loop
  master.ButtonX.pressed(calibrate);

  toggle.setMaxTorque(100, vex::percent);

  // B toggle: spin until the AI Vision sensor sees the next color
  bool lastB = false;
  bool toggling = false;
  int startColor = 0;
  int expectedColor = 0;
  int newColor = 0;
  int changedCount = 0;
  int toggleTime = 0;

  while (1) {
    // This is the main execution loop for the user control program.
    // Each time through the loop your program should update motor + servo
    // values based on feedback from the joysticks.

    // ........................................................................
    // Insert user code here. This is where you use the joystick values to
    // update your motors, etc.
    // 0........................................................................
    // Toggle once per press, without pausing the rest of the loop
    bool currentL1 = master.ButtonL1.pressing();
    if (currentL1 && !lastL1) {
      motorState = !motorState;
      if (motorState) {
        claw.spin(fwd, 100, pct);
      } else if (!motorState) {
        claw.spin(reverse, 100, pct);
      }
    }
    lastL1 = currentL1;


    // Start a color toggle once per B press
    bool currentB = master.ButtonB.pressing();
    if (currentB && !lastB && !toggling) {
      startColor = seenToggleColor();
      if (startColor == 0) {
        // No toggle in view, so there's no color to move away from
        master.Screen.clearLine(3);
        master.Screen.setCursor(3, 1);
        master.Screen.print("NO TOGGLE SEEN");
      } else {
        expectedColor = nextToggleColor(startColor);
        newColor = 0;
        changedCount = 0;
        toggleTime = 0;
        toggling = true;
      }
    }
    lastB = currentB;

    if (master.ButtonY.pressing()){
      // Manual control cancels a B toggle in progress
      toggling = false;
      // Full voltage gives the toggle maximum power instead of velocity control
      toggle.spin(vex::forward, 20, vex::percent);
      toggle.spin(vex::forward, 100, volt);
    }else if (toggling){
      // Require 3 readings in a row of the same new color so passing an edge doesn't stop it early
      int seen = seenToggleColor();
      if (seen != 0 && seen != startColor) {
        changedCount = (seen == newColor) ? changedCount + 1 : 1;
        newColor = seen;
      } else {
        changedCount = 0;
      }
      toggleTime += 20;

      // Stop on the next color, or after 2 seconds if it never sees one
      if (changedCount >= 3 || toggleTime >= 2000) {
        toggling = false;
        toggle.spin(fwd,0,pct);

        // Show where it landed, and flag it if toggleOrder is backwards
        master.Screen.clearLine(3);
        master.Screen.setCursor(3, 1);
        if (changedCount < 3) {
          master.Screen.print("TOGGLE TIMED OUT");
        } else if (newColor != expectedColor) {
          master.Screen.print("%s CHECK ORDER", toggleNames[newColor]);
        } else {
          master.Screen.print("TOGGLE %s", toggleNames[newColor]);
        }
      } else {
        toggle.spin(vex::forward, 100, volt);
      }
    }else{
      toggle.spin(fwd,0,pct);
    }

    if (master.ButtonR1.pressing()){
      elevator.spin(fwd,-150,pct);
    }else if (master.ButtonR2.pressing()){
      elevator.spin(fwd,150,pct);
    }else{
      elevator.spin(fwd,0,pct);
    }

    //Replace this line with chassis.control_tank(); for tank drive 
    //or chassis.control_holonomic(); for holo drive.
    chassis.control_arcade();

    wait(20, msec); // Sleep the task for a short amount of time to
                    // prevent wasted resources.
  }
}

//
// Main will set up the competition functions and callbacks.
//
int main() {
  // Set up callbacks for autonomous and driver control periods.
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);
  

  // Run the pre-autonomous function.
  pre_auton();

  // Prevent main from exiting with an infinite loop.
  while (true) {
    wait(100, msec);
  }
}
