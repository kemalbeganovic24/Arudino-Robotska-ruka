#include <Servo.h>

Servo servoWAIST; 
Servo servoSHOULDER;

Servo servoELBOW;
Servo servoGRIPPER;

int posincrement = 1;

//Džojstici
int jtGRIPPER  = A0; 
int jtSHOULDER = A1; 
int jtELBOW    = A2; 
int jtWAIST    = A3; 

int posWAIST = 90, posSHOULDER = 90, posELBOW = 90, posGRIPPER = 90;

void setup() {
  Serial.begin(9600);
  
  //TAČNI PINOVI SA HARDVERA:
  servoWAIST.attach(3);
  servoSHOULDER.attach(5);
  servoELBOW.attach(6);
  servoGRIPPER.attach(9);
  
  delay(100);
  
  servoSHOULDER.write(posSHOULDER);
  servoELBOW.write(posELBOW);
  servoGRIPPER.write(posGRIPPER);
  servoWAIST.write(posWAIST);
}

void loop() {
  kontrolaServo(jtWAIST, servoWAIST, posWAIST);
  kontrolaServo(jtSHOULDER, servoSHOULDER, posSHOULDER);
  kontrolaServo(jtELBOW, servoELBOW, posELBOW);
  kontrolaServo(jtGRIPPER, servoGRIPPER, posGRIPPER);

  delay(30); 
}


void kontrolaServo(int pin, Servo &servo, int &pos) {
  int analogValue = analogRead(pin);

  if (analogValue < 400) {
    pos -= posincrement;
    if (pos < 0) pos = 0;
  } else if (analogValue > 600) {
    pos += posincrement;
    if (pos > 180) pos = 180;
  } else {
    return; 
  }

  servo.write(pos);
}