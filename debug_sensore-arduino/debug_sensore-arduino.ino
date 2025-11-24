//debug sensore pioggia dopo 1 scatto, scatterebbe al secondo quindi il primo è stato indotto 
// verificare su seriale e sul pin 13 di arduino se acceso il rosso (led L su arduino_uno cinese)
// 1 prova con resistenza in serie tra gnd e interrupt per 10h # risultato = 

#define led_rosso  13
#define led_verde  12
#define relay_pin  5
int conto = 0;
int stato = 0;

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
  stato = 0;
}

void loop() {
  attachInterrupt(digitalPinToInterrupt(3), Conto, FALLING);

if (stato == 1){conto++; Serial.print("contatti: "); Serial.println(conto); stato = 0; if (conto > 2){digitalWrite(led_rosso, HIGH); digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH);}} 

delay (5000);
Serial.println(conto);
}

void Conto (){stato = 1;}


/*        vecchio shetch provare se adesso non da errori 
 *
 * 
 * 
 * 
#define led_rosso  13
#define led_verde  12
#define relay_pin  5
int conto = 0;


void setup() {
  Serial.begin(9600);
  pinMode(3,INPUT_PULLUP);
  pinMode(led_rosso,OUTPUT);
  pinMode(led_verde,OUTPUT);
  digitalWrite(led_rosso,LOW);
  digitalWrite(led_verde,HIGH);
  conto = 0;
}

void loop() {
  attachInterrupt(digitalPinToInterrupt(3), Conto, FALLING);
delay (5000);
Serial.println(conto);
}

void Conto (){conto++; Serial.print("contatti: "); Serial.println(conto); if (conto > 3){digitalWrite(led_rosso, HIGH); digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH);}}
 * 
 * 
 * 
 * 
 * 
 * 
 */
