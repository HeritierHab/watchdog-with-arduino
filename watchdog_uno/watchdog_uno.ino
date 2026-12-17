#include <avr/wdt.h> // Bibliothèque watchdog

void setup() {
  Serial.begin(9600);
  Serial.println("Démarrage...");

  // Active le watchdog avec un délai de 2 secondes
  wdt_enable(WDTO_2S);
}

void loop() {
  Serial.println("Boucle OK");

  // Réinitialise le watchdog (important)
  wdt_reset();

  delay(1000); // Simule un travail
}