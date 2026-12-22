#include "robot_config.hpp"

pros::Controller controller(pros::E_CONTROLLER_MASTER);

pros::MotorGroup left_motors({-1, 2}, pros::MotorGearset::blue);
pros::MotorGroup right_motors({3, -4}, pros::MotorGearset::blue);

lemlib::Drivetrain drivetrain(&left_motors, &right_motors, 10, lemlib::Omniwheel::NEW_325, 360, 2); // need to change these values to match the robot

pros::MotorGroup cascade_motors({5, 6}, pros::MotorGearset::green);
pros::Motor intake_motor(7, pros::MotorGearset::green); 
pros::Motor roller_motor(8, pros::MotorGearset::green); // for banshee intake and outake
pros::Motor pivot_motor(9, pros::MotorGearset::red); // for banshee wrist
pros::Motor toggle_motor(10, pros::MotorGearset::green); // for wall toggles

pros::Imu imu(11);
pros::Rotation horizontal_rotation_sensor(-12); // may need to change negation depending on how the sensor is mounted
pros::Rotation vertical_rotation_sensor(-13);

lemlib::TrackingWheel horizontal_tracking_wheel(&horizontal_rotation_sensor, lemlib::Omniwheel::NEW_2, 1.5); // values need to match robot
lemlib::TrackingWheel vertical_tracking_wheel(&vertical_rotation_sensor, lemlib::Omniwheel::NEW_2, -1);

lemlib::OdomSensors sensors(&vertical_tracking_wheel, nullptr, &horizontal_tracking_wheel, nullptr, &imu);

// for tuning
lemlib::ControllerSettings lateral_controller(80, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              4, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

lemlib::ControllerSettings angular_controller(5, // proportional gain (kP)
                                              0, // integral gain (kI)
                                              23, // derivative gain (kD)
                                              0, // anti windup
                                              0, // small error range, in inches
                                              0, // small error range timeout, in milliseconds
                                              0, // large error range, in inches
                                              0, // large error range timeout, in milliseconds
                                              0 // maximum acceleration (slew)
);

lemlib::ExpoDriveCurve throttleCurve(3, 10, 1.019);
lemlib::ExpoDriveCurve steerCurve(3, 10, 1.019);

lemlib::Chassis chassis(drivetrain, lateral_controller, angular_controller, sensors, &throttleCurve, &steerCurve);