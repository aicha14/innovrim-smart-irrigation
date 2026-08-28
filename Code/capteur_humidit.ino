void setup(){
  Serial.begin(9600);
  pinMode(A0, INPUT);
}
 void loop(){
  int humidite = analogRead(A0);
  Serial.print("humidie");
 Serial.print("="); 
if(humidite<370)
 {
  Serial.println("sol mouillé");
 }
 if(humidite >= 370 and humidite < 700)
 {
  Serial.println("sol humide");
 }
if((humidite >= 600 and humidite < 1000))
 {
  Serial.println("sol sec, pensez à arroser");

   }
    }
