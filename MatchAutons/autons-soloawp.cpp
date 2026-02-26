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
  chassis.set_drive_constants(12, 1.5, 0, 10, 0); // 1.5 kp, 10 kd
  chassis.set_heading_constants(6, .4, 0, 1, 0);
  chassis.set_turn_constants(12, .4, 0, 3, 15); // .4 kp, 3 kd
  chassis.set_swing_constants(12, .3, .001, 2, 15);

  // Each exit condition set is in the form of (settle_error, settle_time, timeout).
  chassis.set_drive_exit_conditions(0.3, 50, 1000);
  chassis.set_turn_exit_conditions(0.3, 10, 800);
  chassis.set_swing_exit_conditions(0.3, 10, 1100);
}

/**
 * Sets constants to be more effective for odom movements.
 * For functions like drive_to_point(), it's often better to have
 * a slower max_voltage and greater settle_error than you would otherwise.
 */

void odom_constants(){
  default_constants();
  chassis.heading_max_voltage = 10;
  chassis.drive_max_voltage = 12;
  chassis.drive_settle_error = 0.2;
  chassis.boomerang_lead = .5;
  chassis.drive_min_voltage = 10;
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

void IntakeLongDelay(){ // thread function
  setIndexerA("block");
  wait(850, msec);
  setIndexerA("top");
  Intake.spin(fwd, 600, rpm);
  wait(1100, msec);
  setIndexerA("block");
  ;
}

void IntakeLongDelay2(){ // thread function
  setIndexerA("block");
  wait(700, msec);
  setIndexerA("top");
  Intake.spin(fwd, 600, rpm);
}

void scraperDelay1(){
  wait(400, msec);
  Scraper.set(true);
  wait(250, msec);
  Scraper.set(false);
  wait(1770, msec);
  Scraper.set(true);
  wait(350, msec);
  Scraper.set(false);
}

void middleScoring(){
  Intake.stop(); 
  setIndexerA("block");
  wait(1000, msec);
  setIndexerA("middle");
  Intake.spin(fwd, 600, rpm); 
  wait(1250, msec);
  setIndexerA("block");
  ;
}

void drive_test(){
  odom_constants();
  chassis.drive_min_voltage = 11.8;
  setIndexerA("block");
  Intake.spin(fwd, 600, rpm);
  chassis.set_drive_exit_conditions(0.3, 100, 1200);
  chassis.drive_distance(30.2); // to disp
  Scraper.set(true);// 
  setIndexerA("block");
  chassis.set_turn_exit_conditions(0.1, 10, 800); // 
  chassis.turn_to_angle(87); // turn to disp
  chassis.drive_min_voltage = 9;
  chassis.set_drive_exit_conditions(0.3, 100, 600);
  chassis.drive_distance(14); // into disp
  chassis.set_turn_exit_conditions(0.3, 50, 150);
  chassis.turn_to_angle(90);
  setIndexerA("block");
  thread s1 = thread(IntakeLongDelay);
  chassis.drive_min_voltage = 11.8;
  chassis.set_drive_exit_conditions(0, 10, 100);
  chassis.drive_distance(-2);
  chassis.set_turn_exit_conditions(0.3, 10, 100);
  chassis.turn_to_angle(90);
  chassis.set_drive_exit_conditions(0.2, 100, 1200);
  chassis.drive_distance(-26);
  Scraper.set(false);
  wait(1000, msec);
  chassis.left_swing_to_angle(233); // tuning needed
  thread scr1 = thread(scraperDelay1);
  chassis.set_drive_exit_conditions(0.2, 0, 1000);
  chassis.drive_min_voltage = 11.8;
  chassis.drive_distance(21);
  chassis.set_turn_exit_conditions(0, 0, 700);
  chassis.turn_to_angle(180);
  chassis.set_drive_exit_conditions(0.2, 0, 2000); // 
  chassis.drive_distance(44);
  chassis.set_drive_exit_conditions(0.2, 0, 800);
  thread mid1 = thread(middleScoring);
  chassis.turn_to_angle(135);
  chassis.set_drive_exit_conditions(0.3, 100, 50); 
  chassis.drive_distance(-7); // not realistic just ramming with pace
  wait(400, msec);
  chassis.set_drive_exit_conditions(0.2, 100, 2000);
  chassis.turn_to_angle(135);
  chassis.drive_distance(47);
  chassis.turn_to_angle(87);
  Scraper.set(true);
  chassis.set_drive_exit_conditions(0.2, 100, 800);
  chassis.drive_distance(28);
  wait(200, msec);
  thread s2 = thread(IntakeLongDelay2);
  chassis.drive_min_voltage = 11.8;
  chassis.set_drive_exit_conditions(0.2, 100, 1200);
  chassis.drive_distance(-24);
  chassis.drive_min_voltage = 10;
  Scraper.set(false);
  wait(1200, msec); 
}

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
