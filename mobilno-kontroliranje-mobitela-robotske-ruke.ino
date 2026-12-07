#include <Servo.h>

Servo servoWAIST;    // Pin 3
Servo servoSHOULDER; // Pin 5
Servo servoELBOW;    // Pin 6
Servo servoGRIPPER;  // Pin 9

int posWAIST = 90;
int posSHOULDER = 90;
int posELBOW = 90;
int posGRIPPER = 90;

const int step = 10; 

void setup() {
  Serial.begin(9600); 

  servoWAIST.attach(3);
  servoSHOULDER.attach(5);
  servoELBOW.attach(6);
  servoGRIPPER.attach(9);

  servoWAIST.write(posWAIST);
  servoSHOULDER.write(posSHOULDER);
  servoELBOW.write(posELBOW);
  servoGRIPPER.write(posGRIPPER);
}

void loop() {
  if (Serial.available() > 0) {
    char command = Serial.read();

    // RAME  GORE - DOLE 
    if (command == 'U') { 
      posSHOULDER += step;
      if (posSHOULDER > 180) posSHOULDER = 180;
    } 
    else if (command == 'D') { 
      posSHOULDER -= step;
      if (posSHOULDER < 0) posSHOULDER = 0;
    } 

    // BAZA  LIJEVO - DESNO
    else if (command == 'L') { 
      posWAIST += step;
      if (posWAIST > 180) posWAIST = 180;
    } 
    else if (command == 'R') { 
      posWAIST -= step;
      if (posWAIST < 0) posWAIST = 0;
    } 

    // LAKAT
    else if (command == 'E') { 
      posELBOW += step;
      if (posELBOW > 180) posELBOW = 180;
    } 
    else if (command == 'B') { 
      posELBOW -= step;
      if (posELBOW < 0) posELBOW = 0;
    } 


    else if (command == 'Z') { 
      posGRIPPER += step;
      if (posGRIPPER > 180) posGRIPPER = 180;
    } 
    else if (command == 'O') { 
      posGRIPPER -= step;
      if (posGRIPPER < 0) posGRIPPER = 0;
    }

    servoSHOULDER.write(posSHOULDER);
    servoWAIST.write(posWAIST);
    servoELBOW.write(posELBOW);
    servoGRIPPER.write(posGRIPPER);
  }
}