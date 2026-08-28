// Définir la broche pour le capteur d'humidité
int pinHumidite = A0;
// Définir la broche du relais pour la pompe
int pinRelais = 7;

// Seuil d'humidité pour déclencher l'arrosage (ajuster selon les besoins)
int seuilHumidite = 30;

void setup() {
  // Initialiser la communication série
  Serial.begin(9600);
  
  // Configurer les broches
  pinMode(pinHumidite, INPUT);
  pinMode(pinRelais, OUTPUT);
  
  // Éteindre la pompe au démarrage
  digitalWrite(pinRelais, HIGH); // État HIGH = pompe éteinte
}

void loop() {
  // Lire la valeur du capteur d'humidité
  int valeurHumidite = analogRead(pinHumidite);
  int pourcentageHumidite = map(valeurHumidite, 1023, 0, 0, 100);
  
  // Afficher l'humidité sur le moniteur série
  Serial.print("Humidite du sol: ");
  Serial.print(pourcentageHumidite);
  Serial.println(" %");
  
  // Vérifier si l'humidité est inférieure au seuil
  if (pourcentageHumidite < seuilHumidite) {
    // Activer la pompe
    Serial.println("Pompe activée - Arrosage en cours...");
    digitalWrite(pinRelais, LOW); // État LOW = pompe activée
    
    // Arrosage pendant un certain temps (en millisecondes)
    delay(5000); // Ajustez cette durée en fonction des besoins d'arrosage
    
    // Désactiver la pompe après l'arrosage
    digitalWrite(pinRelais, HIGH);
    Serial.println("Pompe désactivée - Arrosage terminé.");
  }
  
  // Attendre avant la prochaine vérification
  delay(1000);
}
