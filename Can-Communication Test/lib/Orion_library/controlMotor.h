#ifndef controlMotor_h
#define controlMotor_h


#include "Arduino.h"
#include "tinymovr.hpp"
#include "Can.h"


class controlMotor{
    private:
        float velocitySetpoint = 0;
        float positionSetpoint = 0;
        int angleToZeroDegrees = 0;
        Tinymovr tinymovr;
        void updateMotorSpeed();
        float calculateSpeedComponent(float angle);

    public:
        controlMotor(int nodeID, int angleToZeroDegrees);

        boolean inClosedLoop();

        void calibrate();
        void setIdle();
        void closedLoop();
        void reset();
        void positionMode();
        void velocityMode();

        void setVelocity(float speed);
        void addVelocity(float relativeSpeed);
        void setPosition(float position);
        void addPosition(float relativePosition);
        
        void driveFixedAngle(float angle, float speed);
        void driveDynamicAngle(float angle, float speed);

        int getID();
        float getTemp();
        float getState();
        float getMode();
        float getPositionEstimate();
        float getVelocityEstimate();
        float getIqEstimate();
        float getIqSetpoint();
        int   getAngle();
        float getPositionSetpoint();
        float getVelocitySetpoint();
        void printInfo();
};

#endif