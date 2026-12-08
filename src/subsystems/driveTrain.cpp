#include "main.h"

//* Although you can use the built in drive controls this allow for better Driver personalization

// The drivecode variable declaration
float pCurve = 0.5;        //? curve for fwd/back
float tCoefficient = 1.1;  //? curve for turn
float tCurve = 0.66;       //? coefficient for turn
double power;
double powerC;
double turn;
double turnC;
bool halfSpeed = false;
double leftDrv;
double rightDrv;

void Drivetrain_opcontrol() {
    // Setting power and turn variables
    power = master.get_analog(ANALOG_LEFT_Y);  // Left stick vertical
    turn = master.get_analog(ANALOG_RIGHT_X);  // Right stick horizontal

    // Calculating velocity
    powerC = ((1 - pCurve) * power) + ((pCurve * pow(power, 3)) / 16129); // don't change 16129
    //https://www.desmos.com/calculator/asjs86sdpy

    // Calculating turn curve
    turnC = tCoefficient * ((1 - tCurve) * turn) + ((tCurve * pow(turn, 3)) / 16129); // don't change 16129

    leftDrv = powerC + turnC;
    rightDrv = powerC - turnC;

    if (master.get_digital(DIGITAL_B)) {
        rightDrv = rightDrv / 2;
    }

    // Arcade Drive, setting the motor velocity
    chassis.drive_set(leftDrv, rightDrv);
}