#include <Servo.h>

// Deklaracija servo motora
Servo servoWAIST;    // Baza / Lijevo - Desno (Pin 3)
Servo servoSHOULDER; // Rame / Gore - Dole (Pin 4)
Servo servoELBOW;    // Lakat / Savij - Ispruži (Pin 6)
Servo servoGRIPPER;  // Hvataljka / Zgrabi - Popusti (Pin 10)

// Pocetne pozicije serva (u stepenima)
int posWAIST = 90;    // Granice: 0 do 180
int posSHOULDER = 90; // Granice: 70 do 180
int posELBOW = 90;    // Granice: 70 do 180
int posGRIPPER = 150; // Granice: 120 do 180

// Korak pomjeranja po ciklusu (Manji broj = finije i mekse kretanje)
const int step = 1;

void setup() {
  // Povezivanje serva na odgovarajuce pinove sa tvog shielda
  servoWAIST.attach(3);
  servoSHOULDER.attach(4);
  servoELBOW.attach(6);
  servoGRIPPER.attach(10);

  // Postavljanje u pocetne pozicije
  servoWAIST.write(posWAIST);
  servoSHOULDER.write(posSHOULDER);
  servoELBOW.write(posELBOW);
  servoGRIPPER.write(posGRIPPER);
}

void loop() {
  // ==========================================
  // DŽOJSTIK 1 (A0 - X osa, A1 - Y osa)
  // ==========================================

  // 1. Džojstik 1 - GORE / DOLE (Pin A1) -> RAME (SHOULDER)
  int j1_Y = analogRead(A1);
  if (j1_Y < 400) {
    posSHOULDER = min(180, posSHOULDER + step); // Lagano dizanje
  } else if (j1_Y > 600) {
    posSHOULDER = max(70, posSHOULDER - step);  // Lagano spustanje
  }
  servoSHOULDER.write(posSHOULDER);

  // 2. Džojstik 1 - LIJEVO / DESNO (Pin A0) -> ZGRABI / POPUSTI (GRIPPER)
  int j1_X = analogRead(A0);
  if (j1_X < 400) {
    posGRIPPER = min(180, posGRIPPER + step);  // Popusti / Otvori
  } else if (j1_X > 600) {
    posGRIPPER = max(120, posGRIPPER - step); // Zgrabi / Zatvori
  }
  servoGRIPPER.write(posGRIPPER);


  // ==========================================
  // DŽOJSTIK 2 (A2 - X osa, A3 - Y osa)
  // ==========================================

  // 3. Džojstik 2 - GORE / DOLE (Pin A3) -> BAZA / UPRAVLJANJE (WAIST)
  int j2_Y = analogRead(A3);
  if (j2_Y < 400) {
    posWAIST = min(180, posWAIST + step); // Polako okreci u jednu stranu
  } else if (j2_Y > 600) {
    posWAIST = max(0, posWAIST - step);   // Polako okreci u drugu stranu
  }
  servoWAIST.write(posWAIST);

  // 4. Džojstik 2 - LIJEVO / DESNO (Pin A2) -> SAVIJ / ISPRUŽI LAKAT (ELBOW)
  int j2_X = analogRead(A2);
  if (j2_X < 400) {
    posELBOW = min(180, posELBOW + step); // Savijaj lakat
  } else if (j2_X > 600) {
    posELBOW = max(70, posELBOW - step);  // Ispruzaj lakat
  }
  servoELBOW.write(posELBOW);


  // Brzina kretanja rukom:
  // Veća vrijednost (npr. 35 ms) = sporije i mekše
  // Manja vrijednost (npr. 15 ms) = brže
  delay(25);
}