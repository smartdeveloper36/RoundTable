#include "SoftwareSerial.h"
#include <Stepper.h>
#include <math.h>

SoftwareSerial MyBlue(4, 3);
const int stepsPerRevolution = 400;
const int stepPin = 9;
const int dirPin = 8;
const int enaPin = 7;
Stepper stepper(stepsPerRevolution, stepPin, dirPin);

bool state = false;
bool orientation = false;
int speed = 300;

void setup() 
{ 
  Serial.begin(9600); 
  MyBlue.begin(9600);

  // put your setup code here, to run once:
  pinMode(enaPin, OUTPUT);
  digitalWrite(enaPin, LOW);
  // stepper.setSpeed(600);
  Serial.println("Initializing...");
  Serial.println("The device started, now you can pair it with bluetooth!");
} 

void loop() {
  
  String receivedString = ""; // Create a string to hold the received data
  while (MyBlue.available()) {
    char receivedChar = MyBlue.read(); // Read the incoming byte
    receivedString += receivedChar; // Append the character to the string
  }
    
  if (receivedString == "a") // on
  {
    state = true;
    Serial.print(receivedString);
    Serial.print("\n");
  }
  else if (receivedString == "b") // off
  {
    state = false;
    Serial.print(receivedString);
    Serial.print("\n");
  }
  else if (receivedString == "c") //ccw
  {
    orientation = true;
    Serial.print(receivedString);
    Serial.print("\n");
  }
  else if (receivedString == "d") //cw
  {
    orientation = false;
    Serial.print(receivedString);
    Serial.print("\n");
  }
   else if (receivedString == "e") //low speed
  {
    speed = 360;
    Serial.print(receivedString);
    Serial.print("\n");
  }
   else if (receivedString == "f") //mid speed
  {
    speed = 720;
    Serial.print(receivedString);
    Serial.print("\n");
  }
   else if (receivedString == "g") //high speed
  {
    speed = 1080;
    Serial.print(receivedString);
    Serial.print("\n");
  }
  if (state)
  {
    stepper.setSpeed(speed);
    if (orientation)
      stepper.step(600);
    else
      stepper.step(-600);
  }
}


