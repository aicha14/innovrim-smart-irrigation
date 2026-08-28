#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

const int pinHumidite   = A0;
const int pinNiveauEau  = 8;
const int pinRelais     = 9;
const int seuilHumidite = 30;

void setup() {
  Serial.begin(9600);
  pinMode(pinNiveauEau, INPUT_PULLUP);
  pinMode(pinRelais, OUTPUT);
  digitalWrite(pinRelais, HIGH);

  lcd.begin(16, 2);
  lcd.setCursor(0, 0); lcd.print("Systeme Pret");
  lcd.setCursor(0, 1); lcd.print("Innovrim");
  delay(2000);
  lcd.clear();
} 

void envoyerJSON(int hum, int niveau, int pompe) {
  Serial.print("{\"humidite\":");
  Serial.print(hum);
  Serial.print(",\"niveau\":");
  Serial.print(niveau);
  Serial.print(",\"pompe\":");
  Serial.print(pompe);
  Serial.println("}");
}

void pompeON()  { digitalWrite(pinRelais, LOW);  }
void pompeOFF() { digitalWrite(pinRelais, HIGH); }

void loop() {
  int hum    = constrain(map(analogRead(pinHumidite), 1023, 0, 100, 0), 0, 100);
  int niveau = digitalRead(pinNiveauEau);

  // SOL SEC (humidite <= 30%)
  if (hum <= seuilHumidite) {

    // Ligne 1 : humidite du sol
    lcd.setCursor(0, 0);
    lcd.print("Humidite: ");
    lcd.print(hum);
    lcd.print("%   ");

    // Reservoir rempli
    if (niveau == LOW) {

      // Ligne 2 : niveau eau ok
      lcd.setCursor(0, 1);
      lcd.print("Niveau eau OK   ");
      envoyerJSON(hum, niveau, 0);
      delay(2000);

      // Pompe ON
      lcd.setCursor(0, 1);
      lcd.print("Arrosage ON     ");
      pompeON();
      envoyerJSON(hum, niveau, 1);
      delay(5000);

      // Pompe OFF
      pompeOFF();
      lcd.setCursor(0, 1);
      lcd.print("Arrosage OFF    ");
      envoyerJSON(hum, niveau, 0);
      delay(2000);

    }
    // Reservoir vide
    else {
      pompeOFF();
      lcd.setCursor(0, 1);
      lcd.print("Remplir Reserv. ");
      envoyerJSON(hum, niveau, 0);
      delay(3000);
    }
  }

  // SOL HUMIDE (humidite > 30%)
  else {
    pompeOFF();

    // Ligne 1 : humidite du sol
    lcd.setCursor(0, 0);
    lcd.print("Humidite: ");
    lcd.print(hum);
    lcd.print("%   ");

    // Ligne 2 : sol humide
    lcd.setCursor(0, 1);
    lcd.print("Sol humide  ");
    envoyerJSON(hum, niveau, 0);
    delay(1000);

    lcd.setCursor(0, 1);
    lcd.print("Pas d arrosage  ");
    delay(2000);
  }
}