#include "vex.h"
#include <thread> // important - lets us do 2 things at once
// this is right long plus middle only
/**
 * Resets the constants for auton movement.
 * Modify these to change the default behavior of functions like
 * drive_distance(). For explanations of the difference between
 * drive, heading, turning, and swinging, as well as the PID and
 * exit conditions, check the docs.
 */

void default_constants(){
  // Each constant set is in the form of (maxVoltage, kP, kI, kD, startI).
  chassis.set_drive_constants(12, 1.5, 0, 10, 0);
  chassis.set_heading_constants(6, .4, 0, 1, 0);
  chassis.set_turn_constants(12, .4, .03, 3, 15);
  chassis.set_swing_constants(12, .3, .001, 2, 15);

  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(1, 450, 1500);
  chassis.set_turn_exit_conditions(0.2, 50, 1200);
  chassis.set_swing_exit_conditions(0.7, 300, 1000);

  //slowing down to 2/3rds of the original speed
  chassis.drive_max_voltage = 8;
  chassis.turn_max_voltage = 8;
  chassis.swing_max_voltage = 8;
  chassis.heading_max_voltage = 4;
}

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 10;
  chassis.drive_max_voltage = 8;
  chassis.drive_settle_error = 3;
  chassis.boomerang_lead = .5;
  chassis.drive_min_voltage = 4;
}

void setIndexerA(std::string state_required){
  if (state_required=="top"){
    UpIndexer.set(true);
    DownIndexer.set(false);
  }
  else if (state_required=="middle"){
UpIndexer.set(false);
    DownIndexer.set(true);
  }
  else if (state_required=="block"){
      UpIndexer.set(true);
  DownIndexer.set(true);
  }
  else{
    ;
  }

}
void shooterLongDelay(){ // thread function
  setIndexerA("block");
  setIndexerA("top");
  Intake.spin(fwd, 600, rpm);
  wait(2000, msec);
  setIndexerA("block");
}


void drive_test(){
  setIndexerA("block");
  chassis.drive_distance(39.6); // to disp
  Intake.spin(fwd, 600, rpm);
  chassis.turn_to_angle(-90); // turn to disp
  Scraper.set(true);
  wait(500, msec);
  chassis.drive_min_voltage = 6;
  chassis.set_drive_exit_conditions(0.5, 0, 800);
  chassis.drive_distance(20.7); // into first disp
  chassis.drive_min_voltage = 5;
  wait(200, msec);  chassis.drive_distance(6);
  wait(650, msec); // block collect
  odom_constants();
  chassis.drive_distance(-2);
  chassis.turn_to_angle(-90);
  chassis.drive_distance(-14); 
  Scraper.set(false);
  chassis.turn_to_angle(0);
  chassis.drive_distance(12);
  chassis.turn_to_angle(-90);
  chassis.drive_min_voltage = 7;
  chassis.set_drive_exit_conditions(0.5, 200, 2000);
  chassis.drive_distance(-81); //long drive
  chassis.drive_min_voltage = 6;
  chassis.turn_to_angle(0);
  chassis.drive_distance(-8);
  chassis.turn_to_angle(90);
  chassis.drive_distance(-15);
  setIndexerA("top");
  Intake.spin(fwd, 600, rpm); //scoring first disp into other side of long goal 
  wait(2200, msec);
  setIndexerA("block");
  Scraper.set(true); //into second dispensor 
  chassis.drive_min_voltage = 5;
  chassis.set_drive_exit_conditions(0.5, 0, 800);
  chassis.turn_to_angle(90);
  chassis.drive_distance(32); //into goal 
  chassis.drive_min_voltage = 6; 
  wait(250, msec);
  chassis.drive_distance(6);
  wait(1100, msec); //dispensor wait time 
  chassis.drive_distance(-4);
  chassis.turn_to_angle(90);
  chassis.drive_distance(-28);
  setIndexerA("top");// scoring 
  Intake.spin(fwd, 600, rpm);
  wait(2200, msec);
  setIndexerA("block");
  chassis.drive_distance(11);
  chassis.turn_to_angle(0);
  chassis.set_drive_exit_conditions(0.2, 30, 4000);
  chassis.drive_distance(-92);
  chassis.turn_to_angle(90);
  Scraper.set(true); //third dispensor 
  wait(300, msec);
  chassis.set_drive_exit_conditions(0.5, 0, 800);
  chassis.drive_distance(20);
  wait(200, msec);
  chassis.drive_distance(5); //into dispensor again
  Scraper.set(false);
  chassis.turn_to_angle(90);
  chassis.drive_distance(-10);
  chassis.turn_to_angle(0);
  chassis.drive_distance(-12.2); // moving before long run
  chassis.turn_to_angle(90); //turn to right long goal channel
  chassis.drive_min_voltage = 7;
  chassis.set_drive_exit_conditions(0.5, 200, 2000);
  chassis.drive_distance(-85); //along the right channel
  chassis.drive_min_voltage = 4;
  chassis.turn_to_angle(-179.99);
  chassis.drive_distance(-12.2); 
  chassis.turn_to_angle(-90);
  chassis.drive_distance(-15);
  setIndexerA("top");
  Intake.spin(fwd, 600, rpm); //shoot third disp blocks
  wait(2000, msec);
  setIndexerA("block");
  Scraper.set(true);
  chassis.drive_min_voltage = 6;
  chassis.drive_distance(4);
  chassis.turn_to_angle(-90);
  chassis.set_drive_exit_conditions(0.5, 0, 800);
  chassis.drive_distance(32); //into fourth disp
  chassis.drive_min_voltage = 5;
  wait(350, msec);
  chassis.drive_distance(6);
  wait(1250, msec);
  chassis.drive_distance(-4);
  chassis.turn_to_angle(-90); //adjust angle
  chassis.drive_distance(-32); //into long goal
  setIndexerA("top");
  Intake.spin(fwd, 600, rpm);
  wait(1700, msec);
  setIndexerA("block");
  Scraper.set(false); //park sequence
  chassis.drive_min_voltage = 8;
  chassis.drive_distance(8);
  chassis.turn_to_angle(-55);
  chassis.set_drive_exit_conditions(0.5, 200, 1500);
  chassis.drive_distance(30);
  chassis.turn_to_angle(-5);
  Intake.spin(reverse, 600, rpm);
  chassis.drive_min_voltage = 12;
  chassis.drive_max_voltage = 12;
  chassis.set_drive_exit_conditions(0.5, 200, 2500);
  chassis.drive_distance(20);
  



}


// distance from one goalto another roughly 93
// distance from goal from parking bay position roughly 18

  /*chassis.drive_distance(6); // detach from long
  chassis.turn_to_angle(0);
  chassis.drive_distance(21); // to near parked zone
  chassis.turn_to_angle(-90);
  chassis.drive_min_voltage = 11.5;
  chassis.drive_max_voltage = 12;
  chassis.set_drive_exit_conditions(0.5, 0, 2000);
  chassis.drive_distance(14); // into the parked zone*/
  // Shooter.spin(fwd, 600, rpm);
  //chassis.drive_distance(6);
  //chassis.turn_to_angle(135);
  //chassis.drive_distance(-7);
  //Descore.set(true);
  //chassis.turn_to_angle(90);
  // chassis.drive_distance(6);
  // LeftMotor.stop(hold);
  // LeftMotor2.stop(hold);
  // LeftMotor3.stop(hold);
  //RightMotor.stop(hold);
  // RightMotor2.stop(hold);
  // RightMotor3.stop(hold);

  



/**
 * The expected behavior is to return to the start angle, after making a complete turn.
 */

void turn_test(){
  chassis.turn_to_angle(5);
  chassis.turn_to_angle(30);
  chassis.turn_to_angle(90);
  chassis.turn_to_angle(225);
  chassis.turn_to_angle(0);
}

/**
 * Should swing in a fun S shape.
 */

void swing_test(){
  chassis.left_swing_to_angle(90);
  chassis.right_swing_to_angle(0);
}

/**
 * A little of this, a little of that; it should end roughly where it started.
 */

void full_test(){
  chassis.drive_distance(24);
  chassis.turn_to_angle(-45);
  chassis.drive_distance(-36);
  chassis.right_swing_to_angle(-90);
  chassis.drive_distance(24);
  chassis.turn_to_angle(0);
}

/**
 * Doesn't drive the robot, but just prints coordinates to the Brain screen 
 * so you can check if they are accurate to life. Push the robot around and
 * see if the coordinates increase like you'd expect.
 */

void odom_test(){
  chassis.set_coordinates(0, 0, 0);
  while(1){
    Brain.Screen.clearScreen();
    Brain.Screen.printAt(5,20, "X: %f", chassis.get_X_position());
    Brain.Screen.printAt(5,40, "Y: %f", chassis.get_Y_position());
    Brain.Screen.printAt(5,60, "Heading: %f", chassis.get_absolute_heading());
    Brain.Screen.printAt(5,80, "ForwardTracker: %f", chassis.get_ForwardTracker_position());
    Brain.Screen.printAt(5,100, "SidewaysTracker: %f", chassis.get_SidewaysTracker_position());
    task::sleep(20);
  }
}

/**
 * Should end in the same place it began, but the second movement
 * will be curved while the first is straight.
 */

void tank_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.turn_to_point(24, 24);
  chassis.drive_to_point(24,24);
  chassis.drive_to_point(0,0);
  chassis.turn_to_angle(0);
}

/**
 * Drives in a square while making a full turn in the process. Should
 * end where it started.
 */

void holonomic_odom_test(){
  odom_constants();
  chassis.set_coordinates(0, 0, 0);
  chassis.holonomic_drive_to_pose(0, 18, 90);
  chassis.holonomic_drive_to_pose(18, 0, 180);
  chassis.holonomic_drive_to_pose(0, 18, 270);
  chassis.holonomic_drive_to_pose(0, 0, 0);
}
