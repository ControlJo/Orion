#include "ControlMotorController.h"

int ballrichtung = 0;
int gelbtor = 0;
int blautor = 0;

motorController controller;

// Liest die Daten vom Pi und speichert sie in ballrichtung, gelbtor und blautor
void doPiCommunication()
{
  String receivedData;
  if(Serial5.available())
  {
    receivedData = Serial5.readStringUntil('\n');
    Serial.println("Werte Empfangen");
    //Serial.println(receivedData);
  }
  sscanf(receivedData.c_str(), "%d %d %d", &ballrichtung, &gelbtor, &blautor);
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Serial5.begin(9600);
  Serial2.begin(9600);
  delay(5000);
}

void loop() {

  delay(100);

  // put your main code here, to run repeatedly:
  doPiCommunication();

  Serial.println("[INFO]: Ballrichtung: " + String(ballrichtung));
  Serial.println("[INFO]: Gelbtor: " + String(gelbtor));
  Serial.println("[INFO]: Blautor: " + String(blautor));
  
  //Serial.println("test");
  controller.takeBall(ballrichtung, gelbtor);

  /*
  if(Serial.available()) {
    char receivedChar = Serial.read();
    switch(receivedChar) {
      default:
        Serial.print(receivedChar);
    }
  }
  */
}