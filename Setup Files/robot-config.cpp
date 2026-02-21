#include "vex.h"

using namespace vex;
using signature = vision::signature;
using code = vision::code;

// A global instance of brain used for printing to the V5 Brain screen.
brain  Brain;

/// VEXcode device constructors
motor LeftMotor = motor(PORT14, ratio6_1, true);
motor LeftMotor2 = motor(PORT12, ratio6_1, true);
motor LeftMotor3 = motor(PORT11, ratio6_1, false);
motor RightMotor = motor(PORT17, ratio6_1, false);
motor RightMotor2 = motor(PORT19, ratio6_1, false);
motor RightMotor3 = motor(PORT15, ratio6_1, true);

motor Intake1 = motor(PORT7, ratio6_1, true);
motor Intake2 = motor(PORT20, ratio6_1, true);

motor_group Intake = motor_group(Intake1, Intake2);

inertial Inertial17 = inertial(PORT16);

controller Controller = controller();

digital_out Scraper = digital_out(Brain.ThreeWirePort.G);
digital_out Descore = digital_out(Brain.ThreeWirePort.H);
digital_out UpIndexer = digital_out(Brain.ThreeWirePort.D);
digital_out DownIndexer = digital_out(Brain.ThreeWirePort.B);

competition Competition;

void vexcodeInit( void ) {
  // nothing to initialize
}
