
#define led_rosso  13
#define led_verde  12
#define relay_pin  5
int conto = 0;
float calcolo = 0;
int i;
long tempo;


void setup() {
 Serial.begin(9600);
  pinMode(3,INPUT_PULLUP);
  pinMode(led_rosso,OUTPUT);
  pinMode(led_verde,OUTPUT);
  pinMode(relay_pin,OUTPUT);
  digitalWrite(led_rosso,LOW);
  digitalWrite(led_verde,HIGH);
  digitalWrite(relay_pin,LOW);
  conto = 0;
 
}

void loop() {
  attachInterrupt(digitalPinToInterrupt(3), Conto, FALLING);
while (conto >= 0 && conto <= 2){for (long i = 86400 ; i>= 0; i-- ){Serial.print("i:");Serial.println(i); digitalWrite(led_rosso, HIGH);digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH); delay (1000);}if(i == 0){conto = 0;} }
while (conto > 3 && conto <= 4){for (long i = 86400 ; i>= 0; i-- ){Serial.print("i:");Serial.println(i); digitalWrite(led_rosso, HIGH);digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH); delay (1000);}if(i == 0){conto = 2;} }
while (conto > 5 ){for (long i = 86400 ; i>= 0; i-- ){Serial.print("i:");Serial.println(i); digitalWrite(led_rosso, HIGH);digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH); delay (1000);}if(i == 0){conto = 4;} }
digitalWrite(led_rosso, LOW); digitalWrite(relay_pin, LOW);digitalWrite(led_verde, HIGH);

}


 void Conto (){conto++;}
