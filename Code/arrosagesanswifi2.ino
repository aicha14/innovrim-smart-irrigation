#include <LiquidCrystal.h>

// Définir les broches
int pinHumidite = A0;      // Capteur d'humidité du sol (analogique)
int pinNiveauEau = 8;      // Capteur de niveau d'eau (digital)
int pinRelais = 9;         // Relais pour électrovanne

// Initialisation de l'écran LCD (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 4, 5, 6, 7);

// Seuils
int seuilHumidite = 30;    // Pourcentage d'humidité minimum requis

void setup() {
  Serial.begin(9600);

  pinMode(pinHumidite, INPUT);
  pinMode(pinNiveauEau, INPUT_PULLUP); // Résistance pull-up interne
  pinMode(pinRelais, OUTPUT);

  digitalWrite(pinRelais, HIGH); // Vanne fermée au démarrage

  // Initialisation de l'écran LCD
  lcd.begin(16, 2);
  lcd.print("Systeme d'arrosage");
  delay(2000);
  lcd.clear();
}

void loop() {
  // Lire l'humidité du sol
  int valeurHumidite = analogRead(pinHumidite);
  int pourcentageHumidite = map(valeurHumidite, 1023, 0, 0, 100);

  // Lire le niveau d'eau
  int niveauEau = digitalRead(pinNiveauEau); // 0 = eau présente, 1 = niveau bas

  // Afficher les données
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Humidite: ");
  lcd.print(pourcentageHumidite);
  lcd.print(" %");

  lcd.setCursor(0, 1);
  if (niveauEau == LOW) {
    lcd.print("Niv. eau: OK");
  } else {
    lcd.print("Niv. eau: Bas");
  }

  delay(2000);

  // Vérifier les conditions d'arrosage
  if (pourcentageHumidite < seuilHumidite && niveauEau == LOW) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Arrosage en cours");
    digitalWrite(pinRelais, LOW); // Ouvrir la vanne
    delay(5000);                 // Temps d'arrosage
    digitalWrite(pinRelais, HIGH); // Fermer la vanne
    lcd.setCursor(0, 1);
    lcd.print("Arrosage termine");
  } else if (pourcentageHumidite >= seuilHumidite) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sol humide");
    lcd.setCursor(0, 1);
    lcd.print("Pas d'arrosage");
  } else if (niveauEau == HIGH) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Eau insuffisante");
    lcd.setCursor(0, 1);
    lcd.print("Remplir reservoir");
  }

  delay(3000); // Pause avant la prochaine lecture
}
