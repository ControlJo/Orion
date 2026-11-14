#include "controlMotor.cpp"
#include "Arduino.h"
#include "FlexCAN_T4.h"
#include "tinymovr.hpp"

// ---------------------- Motor objects --------------------------
controlMotor motorVorneLinks(3, 150);
controlMotor motorVorneRechts(1, 30);
controlMotor motorHinten(2, 270);

// ---------------------- Arduino setup -----------------------------
void setup()
{
  Serial.begin(115200);
  while (!Serial && millis() < 2000) {}

  // Start CAN1 @ 1 Mbps
  Can1.begin();
  Can1.setBaudRate(1000000);
  Can1.enableFIFO();
  Can1.setFIFOFilter(ACCEPT_ALL);

  Serial.println("Teensy + FlexCAN_T4 ready.");
}

// ---------------------- Motor control commands -----------------------------

void driveFixedAngle(float angle, float speed) {
  motorVorneLinks.driveFixedAngle(angle, speed);
  motorVorneRechts.driveFixedAngle(angle, speed);
  motorHinten.driveFixedAngle(angle, speed);
}

void driveDynamicAngle(float angle, float speed) {
  motorVorneLinks.driveDynamicAngle(angle, speed);
  motorVorneRechts.driveDynamicAngle(angle, speed);
  motorHinten.driveDynamicAngle(angle, speed);
}

void turn(float speed) {
  motorVorneLinks.addVelocity(-speed);
  motorVorneRechts.addVelocity(-speed);
  motorHinten.addVelocity(-speed);
}

void velocitymode() {
  motorVorneLinks.velocityMode();
  motorVorneRechts.velocityMode();
  motorHinten.velocityMode();
}

// ---------------------- Arduino loop -----------------------------
void loop()
{
  while (Serial.available() > 0) {
    char receivedChar = Serial.read();

    // ---------------- Normale Buchstabenbefehle ----------------
    if (receivedChar == 'Q') {
      Serial.println("Received Calibration command");
      motorVorneLinks.calibrate();
      motorVorneRechts.calibrate();
      motorHinten.calibrate();
    }
    else if (receivedChar == 'A') {
      Serial.println("Received Closed Loop command");
      motorVorneLinks.closedLoop();
      motorVorneRechts.closedLoop();
      motorHinten.closedLoop();
      motorVorneLinks.positionMode(); // Position Mode
      motorVorneRechts.positionMode();
      motorHinten.positionMode();
    }
    else if (receivedChar == 'Z') {
      Serial.println("Received Idle command");
      motorVorneLinks.setIdle();
      motorVorneRechts.setIdle();
      motorHinten.setIdle();
    }
    else if (receivedChar == 'R') {
      Serial.println("Received reset command");
      motorVorneLinks.reset();
      motorVorneRechts.reset();
      motorHinten.reset();
    }
    else if (receivedChar == '<') {
      Serial.println("Received L turn command");
      motorVorneLinks.addPosition(-8192);
      motorVorneRechts.addPosition(-8192);
      motorHinten.addPosition(-8192);
    }
    else if (receivedChar == '>') {
      Serial.println("Received R turn command");
      motorVorneLinks.addPosition(8192);
      motorVorneRechts.addPosition(8192);
      motorHinten.addPosition(8192);
    }
    else if (receivedChar == 'I') {
      motorVorneLinks.info();
      motorVorneRechts.info();
      motorHinten.info();
    }
    else if (receivedChar == 'V') {
      Serial.println("Switching to Velocity Mode");
      velocitymode();
    }
    else if( receivedChar == 'p') {
      motorVorneLinks.addVelocity(1);
      Serial.print("Current velocity setpoint: ");
      Serial.println(motorVorneLinks.getVelocitySetpoint());
    }
    else if( receivedChar == 'o') {
      motorVorneLinks.addVelocity(-1);
      Serial.print("Current velocity setpoint: ");
      Serial.println(motorVorneLinks.getVelocitySetpoint());
    }
    // ----------------- driving control ---------------------
    else if( receivedChar == 'w') {
      //Serial.print("Received forwards drive command");
      driveDynamicAngle(0, 100);
    }
    else if( receivedChar == 's') {
      //Serial.print("Received backwards drive command");
      driveDynamicAngle(180, 100);
    }
    else if( receivedChar == 'a') {
      //Serial.print("Received left drive command");
      driveDynamicAngle(270, 100);
    }
    else if( receivedChar == 'd') {
      //Serial.print("Received right drive command");
      driveDynamicAngle(90, 100);
    }
    else if( receivedChar == 'q') {
      //Serial.print("Received left turn command");
      turn(-100);
    }
    else if( receivedChar == 'e') {
      //Serial.print("Received right turn command");
      turn(100);
    }
    else if( receivedChar == 'x') {
      //Serial.print("Received stop command");
      motorVorneLinks.setVelocity(0);
      motorVorneRechts.setVelocity(0);
      motorHinten.setVelocity(0);
    }
  }
  delay(50);
}