#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Définir les broches
int pinHumidite = A0;      // Capteur d'humidité du sol
int pinNiveauEau = 8;      // Capteur de niveau à flotteur
int pinRelais = 7;         // Relais pour électrovanne

// Seuils
int seuilHumidite = 30;

void setup() {

  // Communication série
  Serial.begin(9600);

  // Configuration des broches
  pinMode(pinHumidite, INPUT);
  pinMode(pinNiveauEau, INPUT_PULLUP);
  pinMode(pinRelais, OUTPUT);

  // Fermer la vanne au démarrage
  digitalWrite(pinRelais, HIGH);

  // Initialisation LCD
  lcd.init();
  lcd.backlight();

  // Message démarrage
  lcd.setCursor(0, 0);
  lcd.print("Systeme Pret");

  lcd.setCursor(0, 1);
  lcd.print("Innovrim");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Lire humidité du sol
  int valeurHumidite = analogRead(pinHumidite);

  int pourcentageHumidite =
      map(valeurHumidite,
          1023,
          0,
          0,
          100);

  // Lire niveau eau
  int niveauEau = digitalRead(pinNiveauEau);

  // Affichage Serial
  Serial.print("Humidite du sol: ");
  Serial.print(pourcentageHumidite);
  Serial.println(" %");

  Serial.print("Niveau d'eau: ");
  Serial.println(niveauEau == LOW ? "OK" : "Trop bas");

  // Affichage LCD ligne 1
  lcd.setCursor(0, 0);
  lcd.print("Humidite:");
  lcd.print(pourcentageHumidite);
  lcd.print("%   ");

  // Conditions arrosage
  if (pourcentageHumidite < seuilHumidite &&
      niveauEau == LOW) {

    Serial.println("Electrovanne ouverte - Arrosage en cours...");

    // LCD ligne 2
    lcd.setCursor(0, 1);
    lcd.print("Arrosage ON   ");

    // Ouvrir vanne
    digitalWrite(pinRelais, LOW);

    delay(5000);

    // Fermer vanne
    digitalWrite(pinRelais, HIGH);

    Serial.println("Electrovanne fermee - Arrosage termine.");

    lcd.setCursor(0, 1);
    lcd.print("Arrosage OFF  ");

    delay(1000);

  } else {

    // Fermer vanne
    digitalWrite(pinRelais, HIGH);

    if (pourcentageHumidite >= seuilHumidite) {

      Serial.println("Sol suffisamment humide - Pas d'arrosage necessaire.");

      lcd.setCursor(0, 1);
      lcd.print("Sol Humide    ");
    }

    if (niveauEau == HIGH) {

      Serial.println("Niveau d'eau trop bas - Veuillez remplir le reservoir.");

      lcd.setCursor(0, 1);
      lcd.print("Eau Trop Bas  ");
    }
  }

  delay(1000);
}