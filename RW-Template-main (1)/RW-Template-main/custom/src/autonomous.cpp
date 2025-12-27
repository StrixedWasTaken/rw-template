#include "vex.h"
#include "utils.h"
#include "pid.h"
#include <ctime>
#include <cmath>
#include <thread>

#include "../include/autonomous.h"
#include "motor-control.h"

// IMPORTANT: Remember to add respective function declarations to custom/include/autonomous.h
// Call these functions from custom/include/user.cpp
// Format: returnType functionName() { code }

double distance_kp = 1.1, distance_ki = 0.1, distance_kd = 7;
double turn_kp = 0.25, turn_ki = 0.01, turn_kd = 2.10;
double heading_correction_kp = 0.8, heading_correction_ki = 0, heading_correction_kd = 4;

double max_slew_accel_fwd = 20;
double max_slew_decel_fwd = 14;
double max_slew_accel_rev = 20;
double max_slew_decel_rev = 14;

void exampleAuton() {
  // Use this for tuning linear and turn pid
  // turnToAngle(90, 2000);
  // turnToAngle(270, 2000);
  // turnToAngle(150, 2000);
  // turnToAngle(160, 2000);
  // turnToAngle(165, 2000);
  // turnToAngle(0, 2000);
  //driveTo(-60, 3000);
}

void exampleAuton2() {

}

int d() {
  wait(430, msec);
  dropdown.set(true);
  return 0;
}

//  123
void elim7ball() {
  //boomerang(12, 12, 1, 90, 0.1, 3000);
  wait(10, msec);
  task dd(d);
  intake.spin(fwd, 100, pct);
  moveToPoint(8, 28, 1, 3000, true, 7);
  wait(300, msec);
  moveToPoint(27.8, 10, -1, 3000);
  turnToAngle(180, 1200);
  intake.spin(reverse, 10, pct);
  driveTo(-16, 3000, true, 8);
  intake.spin(fwd, 100, pct);
  ball_stopper.set(true);
  wait(3, sec);
  ball_stopper.set(false);
  dropdown.set(true);
  moveToPoint(30, -6, 1, 3000, true, 7);
  driveChassis(6, 6);
  wait(1.15, sec);
  driveChassis(0, 0);
  moveToPoint(30.65, 16, -1, 3000, true, 10);
  ball_stopper.set(true);
  wait(2.5, sec);
  ball_stopper.set(false);
  intake.stop();
  driveTo(5, 1000);
  turnToAngle(270, 1200);
  driveTo(5, 1000);
  turnToAngle(0, 1200);
  driveTo(20, 3000, true, 6);
  //height_changer.set(false);
  // moveToPoint(24, 24, 1, 2000, false);
   //moveToPoint(48, 48, 1, 2000, true);
  // moveToPoint(24, 24, -1, 2000,- true);
  // moveToPoint(0, 0, 1, 2000, true);
  // correct_angle = 0;
  // driveTo(24, 2000, false, 8);
  // turnToAngle(90, 800, false);
  // turnToAngle(180, 800, true);
}

double arm_pid_target = 0, arm_load_target = 60, arm_store_target = 250, arm_score_target = 470;

/*
 * armPID
 * Runs a single PID update for the arm motor to reach the specified target position.
 * - arm_target: Desired arm position (degrees).
 */
// void armPID(double arm_target) {
//   PID pidarm = PID(0.1, 0, 0.5); // Initialize PID controller for arm
//   pidarm.setTarget(arm_target);   // Set target position
//   pidarm.setIntegralMax(0);  
//   pidarm.setIntegralRange(1);
//   pidarm.setSmallBigErrorTolerance(1, 1);
//   pidarm.setSmallBigErrorDuration(0, 0);
//   pidarm.setDerivativeTolerance(100);
//   pidarm.setArrive(true);
//   arm_motor.spin(fwd, pidarm.update(arm_motor.position(deg)), volt); // Apply PID output to arm motor
// }

/*
 * armPIDLoop
 * Continuously runs the arm PID control in a separate thread, keeping the arm at the target position.
 */
// void armPIDLoop() {
//   while(true) {
//     armPID(arm_pid_target); // Continuously update arm position
//     wait(10, msec);
//   }
// }


/*
 * intakeThread
 * Runs the intake until an object is detected by the optical or distance sensor, then stops the intake.
 * Used for picking up rings or other objects during autonomous.
 */
// void intakeThread(){
//   optical_sensor.setLight(ledState::on);      // Turn on optical sensor light
//   optical_sensor.setLightPower(100);          // Set light power to max
//   while(!optical_sensor.isNearObject() && intake_distance.objectDistance(mm) > 50){
//     wait(10, msec);                           // Wait until object is detected
//   }
//   intake_motor.stop(hold);                    // Stop intake motor and hold
// }

/*
 * redGoalRush
 * 2024-2025 World Championship runner-up(1698V) autonomous routine.
 * This routine executes a complex sequence to rush, grab, and score mobile goals and rings.
 * It uses multiple threads for simultaneous arm, clamp, and intake control.
 */
