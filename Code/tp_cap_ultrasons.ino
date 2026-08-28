int Duration,Distance;
 
 int tiger=8;
int echo=9;
int a=7;

void setup() {
  pinMode(tiger,OUTPUT);
  pinMode(echo,INPUT);
    pinMode(a,OUTPUT);


  Serial.begin(9600);

}

void loop () {
  digitalWrite(tiger,HIGH);
  delayMicroseconds(1000);
  digitalWrite(tiger,LOW);
  Duration=pulseIn(echo,HIGH);
  Distance=(Duration/2)/29.1;

  Serial.println("Distance en cm :");
   Serial.println(Distance);
Serial.println("CM");
delay(500);
if (Distance<10)
{ digitalWrite(a,HIGH);
delay(1000);
}
else
{ digitalWrite(a,LOW);
delay(1000);
}
}

