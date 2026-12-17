#include <ESP8266WiFi.h>

const char* ssid     = "TonSSID";
const char* password = "TonMotDePasse";

unsigned long dernierCheck = 0;
const unsigned long timeoutTache = 5000; // 5 sec max pour une tâche

bool tacheEnCours = false;

void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println("Démarrage...");

  // Connexion WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connexion au WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500); // Laisse respirer le watchdog
    Serial.print(".");
  }
  Serial.println("\nWiFi connecté !");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Vérifie si une tâche prend trop de temps
  if (tacheEnCours && (millis() - dernierCheck > timeoutTache)) {
    Serial.println("⚠ Blocage détecté ! Redémarrage...");
    ESP.restart(); // Redémarre l'ESP
  }

  // Lance une tâche critique
  tacheEnCours = true;
  dernierCheck = millis();
  effectuerTache();
  tacheEnCours = false;

  delay(1000); // Laisse respirer le WDT logiciel
}

void effectuerTache() {
  Serial.println("Exécution de la tâche...");
  
  // Simulation : si le nombre aléatoire est 3 → boucle bloquée
  int hasard = random(0, 10);
  if (hasard == 3) {
    Serial.println("Simulation de blocage...");
    while (true) {
      // Aucun yield → le watchdog va reset
      // ESP.reset(); // Optionnel si on veut reset plus vite
    }
  } else {
    delay(500); // Tâche normale
    Serial.println("Tâche terminée.");
  }
}