// Définir les broches
int pinHumidite = A0;      // Capteur d'humidité du sol (analogique)
int pinNiveauEau = 8;      // Capteur de niveau à flotteur (digital)
int pinRelais = 7;         // Relais pour électrovanne

// Seuils
int seuilHumidite = 30;    // Pourcentage d'humidité minimum requis

void setup() {
  Serial.begin(9600);

  pinMode(pinHumidite, INPUT);
  pinMode(pinNiveauEau, INPUT_PULLUP); // Utilise résistance pull-up interne
  pinMode(pinRelais, OUTPUT);

  digitalWrite(pinRelais, HIGH); // Vanne fermée au démarrage
}

void loop() {
  int valeurHumidite = analogRead(pinHumidite);
  int pourcentageHumidite = map(valeurHumidite, 1023, 0, 0, 100);

  int niveauEau = digitalRead(pinNiveauEau); // 0 = eau présente, 1 = niveau bas

  // Afficher les données
  Serial.print("Humidite du sol: ");
  Serial.print(pourcentageHumidite);
  Serial.println(" %");

  Serial.print("Niveau d'eau: ");
  Serial.println(niveauEau == LOW ? "OK" : "Trop bas");

  if (pourcentageHumidite < seuilHumidite && niveauEau == LOW) {
    Serial.println("Electrovanne ouverte - Arrosage en cours...");
    digitalWrite(pinRelais, LOW); // Vanne ouverte
    delay(5000);
    digitalWrite(pinRelais, HIGH); // Vanne fermée
    Serial.println("Electrovanne fermée - Arrosage terminé.");
  } else {
    if (pourcentageHumidite >= seuilHumidite) {
      Serial.println("Sol suffisamment humide - Pas d'arrosage nécessaire.");
    }
    if (niveauEau == HIGH) {
      Serial.println("Niveau d'eau trop bas - Veuillez remplir le réservoir.");
    }
  }

  delay(1000);
}