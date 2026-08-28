#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int pinHumidite   = A0;
const int pinNiveauEau  = 8;
const int pinRelais     = 9;
const int seuilHumidite = 60;

// ─────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(pinNiveauEau, INPUT_PULLUP);
  pinMode(pinRelais, OUTPUT);
  digitalWrite(pinRelais, LOW);  // pompe arretee au demarrage

  lcd.begin(16, 2);
  lcd.setCursor(0, 0); lcd.print("Systeme Pret");
  lcd.setCursor(0, 1); lcd.print("Innovrim");
  delay(2000);
  lcd.clear();
}

// ─────────────────────────────────────────
void envoyerJSON(int hum, int niveau, int pompe) {
  Serial.print("{\"humidite\":");
  Serial.print(hum);
  Serial.print(",\"niveau\":");
  Serial.print(niveau);
  Serial.print(",\"pompe\":");
  Serial.print(pompe);
  Serial.println("}");
}

void afficherHumidite(int hum) {
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 0);
  lcd.print("Humidite: ");
  lcd.print(hum);
  lcd.print("%");
}

void afficherLigne2(const char* msg) {
  lcd.setCursor(0, 1);
  lcd.print("                ");
  delay(200);
  lcd.setCursor(0, 1);
  lcd.print(msg);
}

// Relais actif HIGH
void pompeON()  { digitalWrite(pinRelais, HIGH); }
void pompeOFF() { digitalWrite(pinRelais, LOW);  }

// ─────────────────────────────────────────
void loop() {
  int hum    = constrain(map(analogRead(pinHumidite), 1023, 0, 0, 100), 0, 100);
  int niveau = digitalRead(pinNiveauEau);

  afficherHumidite(hum);

  // ── SOL SEC (humidite <= 30%) ──────────
  if (hum <= seuilHumidite) {

    if (niveau == LOW) {

      afficherLigne2("Niveau eau OK");
      envoyerJSON(hum, niveau, 0);
      delay(2000);

      afficherLigne2("Arrosage ON");
      pompeON();
      envoyerJSON(hum, niveau, 1);
      delay(10000);

      pompeOFF();
      afficherLigne2("Arrosage OFF");
      envoyerJSON(hum, niveau, 0);
      delay(2000);

    } else {
      pompeOFF();
      afficherLigne2("Remplir Reserv.");
      envoyerJSON(hum, niveau, 0);
      delay(3000);
    }
  }

  // ── SOL HUMIDE (humidite > 30%) ────────
  else {
    pompeOFF();

    afficherLigne2("Sol humide");
    envoyerJSON(hum, niveau, 0);
    delay(1500);

    afficherLigne2("Pas d arrosage");
    delay(1500);
  }
}