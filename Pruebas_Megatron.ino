#include <Wire.h>
#include <Adafruit_VL53L0X.h>

#define PWMA 1
#define AIN1 5
#define AIN2 3
#define PWMB 12
#define BIN1 11
#define BIN2 9
#define STBY 7

#define QTR1 6
#define QTR2 10
#define QTR3 13
#define QTR4 2

#define FRENTE 38
#define DERECHA 21
#define IZQUIERDA 36
#define ATRAS 8
#define Pin_SCL 35
#define Pin_SDA 33

#define PULSADOR 15

#define Rival 300

#define Umbral 3800

int ADerecha, AIzquierda, TDerecha, TIzquierda;

void PARAR () {
  analogWrite(PWMA, 255);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, HIGH);

  analogWrite(PWMB, 255);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, HIGH);
}
void RETROCEDER (){

  analogWrite(PWMA, 255);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  analogWrite(PWMB, 255);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}

void ATACAR (){

  analogWrite(PWMA, 255);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);

  analogWrite(PWMB, 255);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}

void GDERECHA (){

  analogWrite(PWMA, 255);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  analogWrite(PWMB, 255);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}

void GIZQUIERDA (){

  analogWrite(PWMA, 255);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);

  analogWrite(PWMB, 255);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}

void LeerQTR (){
  ADerecha = analogRead (QTR1);
  AIzquierda = analogRead (QTR2);
  TDerecha = analogRead (QTR3);
  TIzquierda = analogRead (QTR4);
}

void MostrarQTR (){
  Serial.print ("QTR1: ");
  Serial.print (ADerecha);
  Serial.print ("|QTR2: ");
  Serial.print (AIzquierda);
  Serial.print ("|QTR3: ");
  Serial.print (TDerecha);
  Serial.print ("|QTR4: ");
  Serial.print (TIzquierda);
}

Adafruit_VL53L0X sensorFrente;
Adafruit_VL53L0X sensorDerecha;
Adafruit_VL53L0X sensorIzquierda;
Adafruit_VL53L0X sensorAtras;

int dFrente, dDerecha, dIzquierda, dAtras;

void IniciarVLX(){
  digitalWrite(FRENTE, LOW);
  digitalWrite(DERECHA, LOW);
  digitalWrite(IZQUIERDA, LOW);
  digitalWrite(ATRAS, LOW);
  delay (10);

  digitalWrite(FRENTE, HIGH);
  delay(10);
  if (!sensorFrente.begin(0x30)) Serial.println("Error: sensor FRENTE");
  sensorFrente.startRangeContinuous();

  digitalWrite(DERECHA, HIGH);
  delay(10);
  if (!sensorDerecha.begin(0x31)) Serial.println("Error: sensor DERECHA");
  sensorDerecha.startRangeContinuous();

  digitalWrite(IZQUIERDA, HIGH);
  delay(10);
  if (!sensorIzquierda.begin(0x32)) Serial.println("Error: sensor IZQUIERDA");
  sensorIzquierda.startRangeContinuous();

  digitalWrite(ATRAS, HIGH);
  delay(10);
  if (!sensorAtras.begin(0x33)) Serial.println("Error: sensor ATRAS");
  sensorAtras.startRangeContinuous();
}

int leerSensor(Adafruit_VL53L0X &sensor) {
  if (sensor.isRangeComplete()) {
    uint16_t d = sensor.readRange();
    uint8_t estado = sensor.readRangeStatus();
    if (estado == 4) return -1;
    return d;
  }
  return -2;
}

void LeerVLX() {
  int v;
  v = leerSensor(sensorFrente);    if (v != -2) dFrente    = v;
  v = leerSensor(sensorDerecha);   if (v != -2) dDerecha   = v;
  v = leerSensor(sensorIzquierda); if (v != -2) dIzquierda = v;
  v = leerSensor(sensorAtras);     if (v != -2) dAtras     = v;
}

void MostrarVLX(){
  Serial.print ("F: ");
  Serial.print (dFrente);
  Serial.print ("|D: ");
  Serial.print (dDerecha);
  Serial.print ("|I: ");
  Serial.print (dIzquierda);
  Serial.print ("|A: ");
  Serial.println (dAtras);
}

bool hayRival(int distancia) {
  return distancia > 0 && distancia < Rival;
}

void AccionInicial() {
  if (hayRival(dFrente)) {
    ATACAR();
    Serial.print("Atacar");
  }
  else if (hayRival(dDerecha)) {
    GDERECHA();
    Serial.print("Derecha");
  }
  else if (hayRival(dIzquierda)) {
    GIZQUIERDA();
    Serial.print("Izquierda");
  }
  else if (hayRival(dAtras)) {
    RETROCEDER(); 
    Serial.print("Retroceder");
  }
  else {
    ATACAR();
    Serial.print("Nada");
  }
}

bool hayLinea() {
  LeerQTR();
  return (ADerecha < Umbral || AIzquierda < Umbral ||
          TDerecha < Umbral || TIzquierda < Umbral);
}

void EvitarLinea() {
  bool fd = ADerecha   < Umbral;
  bool fi = AIzquierda < Umbral;
  bool td = TDerecha   < Umbral;
  bool ti = TIzquierda < Umbral;

  if (fd && fi) {
    PARAR();      delay(20);
    RETROCEDER(); delay(150);
    GDERECHA();   delay(150);
  }
  else if (fd) {
    PARAR();       delay(20);
    RETROCEDER();  delay(100);
    GIZQUIERDA();  delay(120);
  }
  else if (fi) {
    PARAR();      delay(20);
    RETROCEDER(); delay(100);
    GDERECHA();   delay(120);
  }
  else if (td || ti) {
    PARAR();  delay(20);
    ATACAR(); delay(150);
  }
}

void setup() {
  pinMode(PWMA, OUTPUT);
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(STBY, OUTPUT);

  pinMode(QTR1, INPUT);
  pinMode(QTR2, INPUT);
  pinMode(QTR3, INPUT);
  pinMode(QTR4, INPUT);

  pinMode(FRENTE, OUTPUT);
  pinMode(DERECHA, OUTPUT);
  pinMode(IZQUIERDA, OUTPUT);
  pinMode(ATRAS, OUTPUT);

  pinMode(PULSADOR, INPUT);

  digitalWrite(STBY, HIGH);

  Serial.begin (115200);
  analogReadResolution (12);

  Wire.begin(Pin_SDA, Pin_SCL);
  Wire.setClock(400000);


  Serial.println("Esperando boton...");
  while (digitalRead(PULSADOR) == HIGH);
  unsigned long inicio = millis();
  delay(20);

  while (millis() - inicio < 5000) {

  }
  Serial.println("Iniciando!");
  AccionInicial();
  delay(33);
 PARAR();
  delay(10);
}

void loop() {
 if (hayLinea()){
  EvitarLinea();
  return;
 }
 LeerVLX();
 AccionInicial();
}