#include "controlMotor.h"

controlMotor::controlMotor(int nodeID, int angleToZeroDegrees)
:tinymovr(nodeID, &send_cb, &recv_cb, &delay_us_cb, 100)
{
  this->angleToZeroDegrees = angleToZeroDegrees;
}

boolean controlMotor::inClosedLoop() { return tinymovr.controller.get_state() == 2; }
void controlMotor::calibrate()    { tinymovr.controller.set_state(1); }
void controlMotor::setIdle()      { tinymovr.controller.set_state(0); }
void controlMotor::closedLoop()   { tinymovr.controller.set_state(2); }
void controlMotor::reset()        { tinymovr.reset();                 }
void controlMotor::positionMode() { tinymovr.controller.position_mode();  }
void controlMotor::velocityMode() { tinymovr.controller.velocity_mode();  }
// from 0 to 100 % | tinymovr max is 100 000 so multiply with 1 000 ( 100 * 1 000 = 100 000)
void controlMotor::updateMotorSpeed() {
  tinymovr.controller.velocity.set_setpoint(velocitySetpoint * 1000); //todo limit
}

void controlMotor::setVelocity(float speed) {
  velocitySetpoint = speed;
  updateMotorSpeed();
}

// method to in-/decrease the velocity based on the previous set value
void controlMotor::addVelocity(float relativeSpeed) {
  velocitySetpoint += relativeSpeed;
  updateMotorSpeed();
}

void controlMotor::setPosition(float position) {
  tinymovr.controller.position.set_setpoint(position);
}

// method to in-/decrease the position based on the set value
void controlMotor::addPosition(float relativePosition) {
  positionSetpoint += relativePosition;
  tinymovr.controller.position.set_setpoint(positionSetpoint);
}

float controlMotor::calculateSpeedComponent(float angle) {
  // get the angle from the weel to driveAngle and put into radians
  double radians = (angle + this->angleToZeroDegrees) * 3.14159 / 180;
  // cosine calculates the speed the motor has to turn to drive into the given direction
  return cos(radians);
}

void controlMotor::driveFixedAngle(float angle, float speed) {
  float motorSpeed = calculateSpeedComponent(angle) * speed;
  setVelocity(motorSpeed);
}

void controlMotor::driveDynamicAngle(float angle, float speed) {
  float motorSpeed = calculateSpeedComponent(angle) * speed;
  addVelocity(motorSpeed);
}

// ------------------- getter methods -----------------------------
int   controlMotor::getID()               { return tinymovr.comms.can.get_id();                         }
float controlMotor::getTemp()             { return tinymovr.get_temp();                                 }
float controlMotor::getState()            { return tinymovr.controller.get_state();                     }
float controlMotor::getMode()             { return tinymovr.controller.get_mode();                      }
float controlMotor::getPositionEstimate() { return tinymovr.sensors.user_frame.get_position_estimate(); }
float controlMotor::getVelocityEstimate() { return tinymovr.sensors.user_frame.get_velocity_estimate(); }
float controlMotor::getIqEstimate()       { return tinymovr.controller.current.get_Iq_estimate();       }
float controlMotor::getIqSetpoint()       { return tinymovr.controller.current.get_Iq_setpoint();       }
int   controlMotor::getAngle()            { return angleToZeroDegrees;                                  }
float controlMotor::getPositionSetpoint() { return positionSetpoint;                                    }
float controlMotor::getVelocitySetpoint() { return velocitySetpoint;                                    }

void controlMotor::printInfo() {
  Serial.print("Device ID: ");            Serial.print(getID());
  Serial.print(", Temp: ");               Serial.print(getTemp());
  Serial.print(", State: ");              Serial.print(getState());
  Serial.print(", Mode: ");               Serial.print(getMode());
  Serial.print("\n");
  Serial.print("Position estimate: ");    Serial.print(getPositionEstimate());
  Serial.print(", Velocity estimate: ");  Serial.print(getVelocityEstimate());
  Serial.print("\n");
  Serial.print("Iq estimate: ");          Serial.print(getIqEstimate());
  Serial.print(", Iq setpoint: ");        Serial.print(getIqSetpoint());
  Serial.print("\n---\n");
}