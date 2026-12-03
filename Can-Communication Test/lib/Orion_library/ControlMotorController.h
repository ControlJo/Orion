#ifndef ControlMotorController_h
#define ControlMotorController_h


#include "controlMotor.h"

class motorController{

    private:
    controlMotor motorLeft;
    controlMotor motorBack;
    controlMotor motorRight;


    public:
    motorController();

    // calls the calibrate method for all motors
    void calibrate();

    float calculateMotorSpeed(controlMotor motor, float driveAngle, int targetVelocity);

    // calculates and sets the speed for all motors to drive with given speed into given direction
    void drive(float angle, float speed);

    // adds a speed to all motors to achieve a turning motion
    void addTurnSpeed(float turnspeed);

    // prints the info of all Motors into the console
    void infoAll();

    void takeBall(float ballDirection, float opponentGoalDirection);

};

#endif