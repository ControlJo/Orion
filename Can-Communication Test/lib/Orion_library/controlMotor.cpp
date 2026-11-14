#include "Arduino.h"
#include "FlexCAN_T4.h"
#include "tinymovr.hpp"

// ---------------------- FlexCAN_T4 instance ----------------------
FlexCAN_T4<CAN1, RX_SIZE_256, TX_SIZE_16> Can1;

// ---------------------- REQUIRED CALLBACKS ------------------------
void send_cb(uint32_t arbitration_id, uint8_t *data, uint8_t data_size, bool rtr)
{
  CAN_message_t tx;
  tx.id = arbitration_id;
  tx.len = data_size;
  tx.flags.extended = 1;
  tx.flags.remote   = rtr;
  for (uint8_t i = 0; i < data_size && i < 8; i++) tx.buf[i] = data[i];
  Can1.write(tx);
}

bool recv_cb(uint32_t *arbitration_id, uint8_t *data, uint8_t *data_size)
{
  CAN_message_t rx;
  if (Can1.read(rx)) {
    *arbitration_id = rx.id;
    *data_size = rx.len;
    for (uint8_t i = 0; i < rx.len && i < 8; i++) data[i] = rx.buf[i];
    return true;
  }
  return false;
}

void delay_us_cb(uint32_t us) { delayMicroseconds(us); }


class controlMotor{

  //-------------------------- Variables ----------------
  // every object of the controlMotor class saves the velocity and position setpoint
  float velocitySetpoint = 0; // ranges from 0 to 100%
  float positionSetpoint = 0;

  // needet for the calculateMotorSpeed() method
  int angleToZeroDegrees;


  private:
  Tinymovr tinymovr;

  public:
  controlMotor(int nodeID, int angleToZeroDegrees)
  :tinymovr(nodeID, &send_cb, &recv_cb, &delay_us_cb, 100)
  {
    this->angleToZeroDegrees = angleToZeroDegrees;
  }


  boolean inClosedLoop() { return tinymovr.controller.get_state() == 2; }

  void calibrate()    { tinymovr.controller.set_state(1); }
  void setIdle()      { tinymovr.controller.set_state(0); }
  void closedLoop()   { tinymovr.controller.set_state(2); }
  void reset()        { tinymovr.reset();                 }
  void positionMode() { tinymovr.controller.position_mode();  }
  void velocityMode() { tinymovr.controller.velocity_mode();  }
  // from 0 to 100 % | tinymovr max is 100 000 so multiply with 1 000 ( 100 * 1 000 = 100 000)
  void applySpeed() {
    tinymovr.controller.velocity.set_setpoint(velocitySetpoint * 1000); //todo limit
  }

  
  void setVelocity(float speed) {
    velocitySetpoint = speed;
    applySpeed();
  }

  // method to in-/decrease the velocity based on the previous set value
  void addVelocity(float relativeSpeed) {
    velocitySetpoint += relativeSpeed;
    applySpeed();
  }
  
  void setPosition(float position) {
    tinymovr.controller.position.set_setpoint(position);
  }

  // method to in-/decrease the position based on the set value
  void addPosition(float relativePosition) {
    positionSetpoint += relativePosition;
    tinymovr.controller.position.set_setpoint(positionSetpoint);
  }
  
  float calculateSpeedComponent(float angle) {
    // get the angle from the weel to driveAngle and put into radians
    double radians = (angle + this->angleToZeroDegrees) * 3.14159 / 180;

    // calculates the speed the motor has to turn
    float speedComponent = (float) cos(radians);
    return speedComponent;
  }

  void driveFixedAngle(float angle, float speed) {
    float motorSpeed = calculateSpeedComponent(angle) * speed;
    setVelocity(motorSpeed);
  }

  void driveDynamicAngle(float angle, float speed) {
    float motorSpeed = calculateSpeedComponent(angle) * speed;
    addVelocity(motorSpeed);
  }

  // ------------------- getter methods -----------------------------

  float getID()               { return tinymovr.comms.can.get_id();                         }
  float getTemp()             { return tinymovr.get_temp();                                 }
  float getState()            { return tinymovr.controller.get_state();                     }
  float getMode()             { return tinymovr.controller.get_mode();                      }
  float getPositionEstimate() { return tinymovr.sensors.user_frame.get_position_estimate(); }
  float getVelocityEstimate() { return tinymovr.sensors.user_frame.get_velocity_estimate(); }
  float getIqEstimate()       { return tinymovr.controller.current.get_Iq_estimate();       }
  float getIqSetpoint()       { return tinymovr.controller.current.get_Iq_setpoint();       }
  int   getAngle()            { return angleToZeroDegrees;                                  }

  float getPositionSetpoint() { return positionSetpoint; }
  float getVelocitySetpoint() { return velocitySetpoint; }

  void info() {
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
};