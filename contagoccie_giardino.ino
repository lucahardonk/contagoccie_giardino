// parametri tarati su 24h


#define led_rosso  13
#define led_verde  12
#define relay_pin  5
int conto = 0;
float calcolo = 0;
int i;
long tempo;
int resto;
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
Calcolo();
delay(1000);
tempo++;

Serial.print("tempo "); Serial.println(tempo );
if (tempo == 86400){Serial.println("passata un' era"); 

if (calcolo > 1.19 && calcolo < 2.02){for (long i = 86400 ; i>= 0; i-- ){Serial.print("i:");Serial.println(i); digitalWrite(led_rosso, HIGH);digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH); delay (1000);}}
if (calcolo > 2.39 && calcolo < 4.02 ){for (long a = 172800 ; a>= 0; a-- ){Serial.print("a:"); Serial.println(a); digitalWrite(led_rosso, HIGH); digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH); delay (1000);}}
if (calcolo > 4.30){for (long b = 259200 ; b>= 0; b-- ){Serial.print("b:");Serial.println(b); digitalWrite(led_rosso, HIGH); digitalWrite(led_verde, LOW); digitalWrite(relay_pin, HIGH); delay (1000);if (b == 0) {digitalWrite(led_rosso, LOW);}}}

digitalWrite(led_rosso, LOW); digitalWrite(relay_pin, LOW);digitalWrite(led_verde, HIGH);
tempo = 0;
conto = 0 ;
}
}


void Conto (){stato = 1;}
void Calcolo (){calcolo = max(0,conto)*0.40; Serial.print("mm pioggia caduti = "); Serial.println(calcolo);  }

  
                                                   

