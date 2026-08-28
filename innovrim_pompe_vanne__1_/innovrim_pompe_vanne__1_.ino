#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int pinHumidite     = A0;
const int pinNiveauEau    = 8;
const int pinRelaisPompe  = 9;
const int pinRelaisVanne  = 10;   // NOUVEAU : relais dedie a l'electrovanne
const int seuilHumidite   = 40;

const int delaiSequence   = 500; // ms, temps de transition vanne <-> pompe

// ─────────────────────────────────────────
void setup() {
  Serial.begin(9600);
  pinMode(pinNiveauEau, INPUT_PULLUP);
  pinMode(pinRelaisPompe, OUTPUT);
  pinMode(pinRelaisVanne, OUTPUT);

  digitalWrite(pinRelaisPompe, LOW);  // pompe arretee au demarrage
  digitalWrite(pinRelaisVanne, LOW);  // vanne fermee au demarrage

  lcd.begin(16, 2);
  lcd.setCursor(0, 0); lcd.print("Systeme Pret");
  lcd.setCursor(0, 1); lcd.print("Innovrim");
  delay(2000);
  lcd.clear();
}

// ─────────────────────────────────────────9600
// pompe et vanne envoyes separement dans le JSON pour un suivi precis cote dashboard
void envoyerJSON(int hum, int niveau, int pompe, int vanne) {
  Serial.print("{\"humidite\":");
  Serial.print(hum);
  Serial.print(",\"niveau\":");
  Serial.print(niveau);
  Serial.print(",\"pompe\":");
  Serial.print(pompe);
  Serial.print(",\"vanne\":");
  Serial.print(vanne);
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

// Relais actifs HIGH (a adapter si ton module est actif LOW)
void vanneON()  { digitalWrite(pinRelaisVanne, HIGH); }
void vanneOFF() { digitalWrite(pinRelaisVanne, LOW);  }
void pompeON()  { digitalWrite(pinRelaisPompe, HIGH); }
void pompeOFF() { digitalWrite(pinRelaisPompe, LOW);  }

// Sequence de demarrage : vanne d'abord, pompe ensuite (evite la surpression)
void demarrerArrosage(int hum, int niveau) {
  vanneON();
  envoyerJSON(hum, niveau, 0, 1);
  delay(delaiSequence);

  pompeON();
  envoyerJSON(hum, niveau, 1, 1);
}

// Sequence d'arret : pompe d'abord, vanne ensuite (evite le coup de belier)
void arreterArrosage(int hum, int niveau) {
  pompeOFF();
  envoyerJSON(hum, niveau, 0, 1);
  delay(delaiSequence);

  vanneOFF();
  envoyerJSON(hum, niveau, 0, 0);
}

// ─────────────────────────────────────────
void loop() {
  int hum    = constrain(map(analogRead(pinHumidite), 1023, 0, 0, 100), 0, 100);
  int niveau = digitalRead(pinNiveauEau);

  afficherHumidite(hum);

  // ── SOL SEC ──────────────────────────
  if (hum <= seuilHumidite) {

    if (niveau == LOW) {

      afficherLigne2("Niveau eau OK");
      envoyerJSON(hum, niveau, 0, 0);
      delay(2000);

      afficherLigne2("Arrosage ON");
      demarrerArrosage(hum, niveau);
      delay(30000);

      arreterArrosage(hum, niveau);
      afficherLigne2("Arrosage OFF");
      delay(2000);

    } else {
      pompeOFF();
      vanneOFF();
      afficherLigne2("Remplir Reserv.");
      envoyerJSON(hum, niveau, 0, 0);
      delay(3000);
    }
  }

  // ── SOL HUMIDE ───────────────────────
  else {
    pompeOFF();
    vanneOFF();

    afficherLigne2("Sol humide");
    envoyerJSON(hum, niveau, 0, 0);
    delay(1500);

    afficherLigne2("Pas d arrosage");
    delay(1500);
  }
}
