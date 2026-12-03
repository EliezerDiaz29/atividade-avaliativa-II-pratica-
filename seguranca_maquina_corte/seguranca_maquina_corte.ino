const int echoPin = 2;
const int trigPin = 3;
const int buzzerPin = 4;
const int buttonPin = 5;
const int greenLedPin = 6;
const int redLedPin = 7;
 
int pressSensorPin = A0;
int fotoPin = A1;
int valorLdr = 0;
int valorFsr = 0;
long duracao = 0;
float distancia = 0;
int controle = 0;
 
void setup()
{
  Serial.begin(9600);
  pinMode(echoPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(fotoPin, INPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(pressSensorPin, INPUT);
}
 
void lightGreen()
{
  digitalWrite(redLedPin, LOW);
  digitalWrite(greenLedPin, HIGH);
}
 
void lightRed()
{
  digitalWrite(redLedPin, HIGH);
  digitalWrite(greenLedPin, LOW);
}
 
void loop()
{
  valorLdr = analogRead(fotoPin);
  valorFsr = analogRead(pressSensorPin);
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duracao = pulseIn(echoPin, HIGH, 30000);
  distancia = (duracao * 0.0343) / 2.0;
  Serial.print("Valor LDR:");
  Serial.println(valorLdr);
  Serial.print("Valor FSR:");
  Serial.println(valorFsr);
  Serial.print("Valor distancia:");
  Serial.print(distancia);
  Serial.println(" cm");
  Serial.println(controle);
  if( digitalRead(buttonPin) == LOW && controle == 0){
    controle = 1;
  }else if(digitalRead(buttonPin) == LOW && controle == 1){
    controle = 0;
    digitalWrite(greenLedPin, LOW);
  }
  if(controle == 1){
      if(valorLdr < 700 || valorFsr < 400 || distancia < 80 || distancia > 150)
    {
       lightRed();
       tone(buzzerPin, 392, 3000);
       delay(100);
       controle = 0;
    } else {
       lightGreen();
    }
  }
}