# Robot Arm – upravljanje džojsticima

Arduino projekat za upravljanje robotskom rukom sa **4 servo motora** pomoću **dva analogna džojstika**. Ruka se pomjera glatko, korak po korak, dok držiš džojstik u nekom smjeru, a kad ga pustiš, ostaje na trenutnoj poziciji.

## Funkcionalnosti

- Upravljanje sa 4 ose: baza, rame, lakat i hvataljka
- Glatko kretanje (1° po ciklusu)
- Softverske granice pokreta koje štite mehaniku ruke
- Podesiva brzina kretanja

## Potrebne komponente

| Komponenta | Količina |
|---|---|
| Arduino Uno / Nano (sa shieldom za servo motore, opcionalno) | 1 |
| Servo motor (npr. SG90 / MG90S / MG996R) | 4 |
| Analogni džojstik modul (KY-023) | 2 |
| Vanjsko napajanje 5–6 V, min. 2 A | 1 |
| Kablovi (jumper žice) | – |
| Mehanička konstrukcija robotske ruke | 1 |

## Šema povezivanja

### Servo motori

| Dio ruke | Pin | Raspon (°) | Početna pozicija (°) |
|---|---|---|---|
| Baza (WAIST) | D3 | 0 – 180 | 90 |
| Rame (SHOULDER) | D4 | 70 – 180 | 90 |
| Lakat (ELBOW) | D6 | 70 – 180 | 90 |
| Hvataljka (GRIPPER) | D10 | 120 – 180 | 150 |

### Džojstici

| Džojstik | Pin modula | Arduino pin |
|---|---|---|
| Džojstik 1 | VRx | A0 |
| Džojstik 1 | VRy | A1 |
| Džojstik 2 | VRx | A2 |
| Džojstik 2 | VRy | A3 |
| Oba | +5V | 5V |
| Oba | GND | GND |

> Pin **SW** (dugme na džojstiku) se trenutno ne koristi.

## Upravljanje

| Džojstik | Pokret | Akcija |
|---|---|---|
| Džojstik 1 | gore / dolje | Rame: podizanje / spuštanje |
| Džojstik 1 | lijevo / desno | Hvataljka: otvaranje / zatvaranje |
| Džojstik 2 | gore / dolje | Baza: rotacija lijevo / desno |
| Džojstik 2 | lijevo / desno | Lakat: savijanje / ispružanje |

Džojstik u neutralnom položaju daje vrijednost oko 512. Pokret se aktivira kad vrijednost padne ispod **400** ili pređe **600** (mrtva zona sprječava slučajno pomjeranje).

## Instalacija

1. Instaliraj [Arduino IDE](https://www.arduino.cc/en/software).
2. Otvori `Robot_Arm/Robot_Arm.ino`.
3. Biblioteka `Servo` dolazi uz Arduino IDE, ne treba je posebno instalirati.
4. Izaberi ploču (**Tools → Board → Arduino Uno**) i port (**Tools → Port**).
5. Klikni **Upload**.

## Podešavanje

U kodu možeš promijeniti:

- **Brzinu kretanja**: `delay(25);` na kraju `loop()` funkcije
  - veća vrijednost (npr. 35) = sporije i mekše
  - manja vrijednost (npr. 15) = brže
- **Veličinu koraka**: `const int step = 1;` (veći broj = brže, ali grublje)
- **Granice pokreta**: vrijednosti u `min()` / `max()` za svaki servo motor, prilagodi ih svojoj konstrukciji
- **Početne pozicije**: varijable `posWAIST`, `posSHOULDER`, `posELBOW`, `posGRIPPER`

## Napomene o napajanju

- Servo motore **ne napajaj preko USB-a** ili 5V pina Arduina. Četiri servo motora povlače previše struje, pa se Arduino resetuje ili se ruka trza.
- Koristi vanjsko napajanje od 5–6 V (min. 2 A, za MG996R i više).
- **GND vanjskog napajanja i GND Arduina moraju biti spojeni.**

## Struktura projekta

```
Robot_Arm/
├── README.md
└── Robot_Arm/
    └── Robot_Arm.ino
```

## Autor

Kemal Beganović
