// Automatski krov na kisu - Uvod u robotiku
// Anja Petrovic (82/2025 RN) i Andrea Ducic (81/2025 RN), rad u paru
//
// NAPOMENA ZA WOKWI SIMULACIJU:
// U simulaciji je POTENCIOMETAR zamena za senzor vode (kise),
// jer Wokwi nema senzor vode sa pinovima S, +, -.
// Potenciometar na minimumu = suvo (0), povecan = mokro (> 0).
// Na pravoj makete se koristi senzor vode (S -> A0, + -> 5V, - -> GND).
//
// Logika: suvo = 0, mokro = vrednost veca od 0

#include <Servo.h>

Servo servo;

const int SENZOR = A0;
const int ZUJALICA = 8;
const int LED = 7;

const int UGAO_ZATVOREN = 0;
const int UGAO_OTVOREN = 90;
const int PRAG_SUVO = 0;

bool otvoren = false;
int ugao = UGAO_ZATVOREN;
int suvoBrojac = 0;

void pomeri(int cilj) {
  while (ugao != cilj) {
    if (ugao < cilj) ugao++;
    else ugao--;
    servo.write(ugao);
    delay(15);
  }
}

void setup() {
  pinMode(LED, OUTPUT);
  servo.attach(9);
  servo.write(UGAO_ZATVOREN);
}

void loop() {
  int vrednost = analogRead(SENZOR);

  if (!otvoren && vrednost > PRAG_SUVO) {
    tone(ZUJALICA, 1000, 400);
    digitalWrite(LED, HIGH);
    pomeri(UGAO_OTVOREN);
    otvoren = true;
    suvoBrojac = 0;
  }

  if (otvoren) {
    if (vrednost <= PRAG_SUVO) suvoBrojac++;
    else suvoBrojac = 0;

    if (suvoBrojac >= 30) {
      digitalWrite(LED, LOW);
      pomeri(UGAO_ZATVOREN);
      otvoren = false;
    }
  }

  delay(100);
}
