#include <webots/Robot.hpp>           // For controlling the robot
#include <webots/Motor.hpp>           // For controlling motors
#include <webots/DistanceSensor.hpp>  // For reading distance sensors
#include <webots/Camera.hpp>
#include <iostream> // For debugging

#define TIME_STEP 32                  // Simulation step time in milliseconds
#define MAX_SPEED 3.5                // Maximum motor speed

using namespace webots;

int main() {
  // Create the robot instance
  Robot robot;

  // Initialize motors
  Motor *front_left_motor = robot.getMotor("w02");
  Motor *front_right_motor = robot.getMotor("w01");
  Motor *rear_left_motor = robot.getMotor("w04");
  Motor *rear_right_motor = robot.getMotor("w03");

  // Set motors to velocity mode
  front_left_motor->setPosition(INFINITY);  // Infinite position for velocity control
  front_right_motor->setPosition(INFINITY);
  rear_left_motor->setPosition(INFINITY);
  rear_right_motor->setPosition(INFINITY);
  
  // Camera
  Camera *camera = robot.getCamera("camera");
  camera->enable(TIME_STEP);
  camera->recognitionEnable(TIME_STEP);

  // Set initial velocity to zero
  front_left_motor->setVelocity(0.0);
  front_right_motor->setVelocity(0.0);
  rear_left_motor->setVelocity(0.0);
  rear_right_motor->setVelocity(0.0);

  // Initialize distance sensors
  DistanceSensor *left_sensor = robot.getDistanceSensor("ds00");
  DistanceSensor *right_sensor = robot.getDistanceSensor("ds01");

  // Enable distance sensors
  left_sensor->enable(TIME_STEP);
  right_sensor->enable(TIME_STEP);

  // Main control loop
 /* int avoidObstacleCounter = 0;
  while (robot.step(TIME_STEP) != -1) {
    // Read distance sensor values
    double left_value = left_sensor->getValue();
    double right_value = right_sensor->getValue();

    // Debugging: Print sensor values to console
    std::cout << "Left Sensor: " << left_value << " | Right Sensor: " << right_value << std::endl;

    // Default motor speeds (move forward)
    double left_speed = MAX_SPEED;
    double right_speed = MAX_SPEED;

    // Obstacle avoidance logic
    if (left_value < 950.0 || right_value < 950.0) {  // If an obstacle is close
      if (left_value < right_value) {
        // Turn right
        left_speed = MAX_SPEED;
        right_speed = -MAX_SPEED;
      } else {
        // Turn left
        left_speed = -MAX_SPEED;
        right_speed = MAX_SPEED;
      }
    }

    // Set motor speeds
    front_left_motor->setVelocity(left_speed);
    front_right_motor->setVelocity(right_speed);
    rear_left_motor->setVelocity(left_speed);
    rear_right_motor->setVelocity(right_speed);
  }
  */
  int avoidObstacleCounter = 0; // Counter for obstacle avoidance
  
  while (robot.step(TIME_STEP) != -1) {
    // Default motor speeds (forward motion)
    double leftSpeed = MAX_SPEED;
    double rightSpeed = MAX_SPEED;
  
    // Obstacle avoidance behavior
    if (avoidObstacleCounter > 0) {
      // If in avoidance mode, decrement counter and set turn motion
      avoidObstacleCounter--;
      leftSpeed = MAX_SPEED;  // Forward on one side
      rightSpeed = -MAX_SPEED; // Reverse on the other side for turning
      

    } else {
      // Read distance sensors
      if (left_sensor->getValue() < 950.0 || right_sensor->getValue() < 950.0) {  
        // Obstacle detected on either side
        avoidObstacleCounter = 60;   // Set duration for turn motion
      }
    }
  
    // Apply motor speeds
    front_left_motor->setVelocity(leftSpeed);
    front_right_motor->setVelocity(rightSpeed);
    rear_left_motor->setVelocity(leftSpeed);
    rear_right_motor->setVelocity(rightSpeed);
  }
  
  
  return 0;
}
