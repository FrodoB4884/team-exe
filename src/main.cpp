#include "lemlib/chassis/chassis.hpp"
#include "robot_config.hpp"
#include "robodash/api.h"

// callback function for center button
void on_center_button() {
	static bool pressed = false;
	pressed = !pressed;
	if (pressed) {
		pros::lcd::set_text(2, "I was pressed!");
	} else {
		pros::lcd::clear_line(2);
	}
}

// Initialize function that runs when the robot is turned on, keep short since it is blocking
void initialize() {
    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate(); // calibrate sensors
    // print position to brain screen
    pros::Task screen_task([&]() {
        while (true) {
            // print robot location to the brain screen
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            // delay to save resources
            pros::delay(20);
        }
    });
}


// Function that runs when the robot is disabled by field control
// Can be used for calibration or resets, no movement
void disabled() {}

// Function that runs after initialize(), and before autonomous when connected to the Field
// Can be used for competition-specific initialization routines, such as an autonomous selector on the LCD
void competition_initialize() {}

// get a path used for pure pursuit
// this needs to be put outside a function
ASSET(auton_example); // '.' replaced with "_" to make c++ happy

// Autonomous routine functions, called when the autonomous period starts
void auton_1() {}

void auton_2() {}

void auton_3() {}

// Create a selector for autonomous routines
rd::Selector selector({
    {"Auton 1", auton_1},
    {"Auton 2", auton_2},
    {"Auton 3", auton_3},
});

// Autonomous function that runs when the autonomous period starts
void autonomous() {
    //chassis.setPose(0,0,0); // the robot now thinks that its at (0,0) with heading of 0 degrees
    selector.run_auton();
}

// Operator control function that runs when the driver control period starts
void opcontrol() {
    // loop forever
    while (true) {
        // get left y and right x positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // move the robot with arcade drive
        chassis.arcade(leftY, rightX);

        // print the status of the emulated screen LCDs
		pros::lcd::print(0, "%d %d %d", (pros::lcd::read_buttons() & LCD_BTN_LEFT) >> 2,
		                 (pros::lcd::read_buttons() & LCD_BTN_CENTER) >> 1,
		                 (pros::lcd::read_buttons() & LCD_BTN_RIGHT) >> 0); 

        // Basic control of the cascade motors using L1 and L2 buttons
		if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
			cascade_motors.move_velocity(200);
		} else if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
			cascade_motors.move_velocity(-200);
		} else {
			cascade_motors.move_velocity(0);
		}

		pros::delay(20);  // Run for 20 ms then update
	}
}