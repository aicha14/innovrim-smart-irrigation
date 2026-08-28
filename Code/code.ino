
int tiger=2;
int echo=4;
int a=7;

int Duration,Distance;

void setup()
{
  pinMode(tiger,OUTPUT);
  pinMode(echo,INPUT);
  Serial.begin(9600);
  pinMode(a,OUTPUT);
  
}
void loop()
{
  digitalWrite(tiger,HIGH);
  delayMicroseconds(1000);
  digitalWrite(tiger,LOW);
  Duration=pulseIn(echo,HIGH);
  Distance=(Duration/2)/29.1;
  Serial.print("cm=");
  Serial.print(Distance);
  delay(500);
   
  
//Vous pouvez changer la distance de détection dessous.
if (Distance<10)
  {
   digitalWrite(a,HIGH);
   delay(100);
   digitalWrite(a,LOW);
    }
 
   
  
    else 
    {
 digitalWrite(a, LOW);
 
  delay(100);
  }

 
}
