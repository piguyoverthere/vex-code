using namespace vex;

extern brain Brain;

//To set up a motor called LeftFront here, you'd use
//extern motor LeftFront;

//Add your devices below, and don't forget to do the same in robot-config.cpp:

extern motor FRmotor;
extern motor FLmotor;
extern motor BRmotor;
extern motor BLmotor;

extern motor toggle;
extern controller master;
extern motor elevatorR;
extern motor elevatorL;
extern motor_group elevator;
extern motor claw;
extern rotation clawRot;
extern rotation elevatorHeight;
extern inertial imu;
extern aivision::colordesc TOGGLE_RED;
extern aivision::colordesc TOGGLE_BLUE;
extern aivision::colordesc TOGGLE_YELLOW;
extern aivision toggleVision;

void vexcodeInit( void );