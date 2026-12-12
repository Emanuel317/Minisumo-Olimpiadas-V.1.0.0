#include <Wire.h>
#include <Adafruit_VL53L0X.h>

#define PWMA 1
#define AIN1 3
#define AIN2 5
#define PWMB 12
#define BIN1 11
#define BIN2 9
#define STBY 7

#define QTR1 6 //Adelnate Derecha
#define QTR2 10 //Adelnate izquierda
#define QTR3 13 //Atras Derecha
#define QTR4 2 //Atras Izquierda

#define FRENTE 38
#define DERECHA 21
#define IZQUIERDA 36
#define ATRAS 8
#define Pin_SCL 35
#define Pin_SDA 33

#define PULSADOR 15

#define Rival 500

int ADerecha, AIzquierda, TDerecha, TIzquierda;

void ATACAR(){

  analogWrite(PWMA, 255);
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  analogWrite(PWMB, 255);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}

void RETROCEDER (){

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

  digitalWrite(DERECHA, HIGH);
  delay(10);
  if (!sensorDerecha.begin(0x31)) Serial.println("Error: sensor DERECHA");

  digitalWrite(IZQUIERDA, HIGH);
  delay(10);
  if (!sensorIzquierda.begin(0x32)) Serial.println("Error: sensor IZQUIERDA");

  digitalWrite(ATRAS, HIGH);
  delay(10);
  if (!sensorAtras.begin(0x33)) Serial.println("Error: sensor ATRAS");
}
int leerSensor(Adafruit_VL53L0X &sensor) {
  VL53L0X_RangingMeasurementData_t medida;
  sensor.rangingTest(&medida, false);  

  if (medida.RangeStatus != 4) {       
    return medida.RangeMilliMeter;
  }
  return -1; 
}

void LeerVLX() {
  dFrente    = leerSensor(sensorFrente);
  dDerecha   = leerSensor(sensorDerecha);
  dIzquierda = leerSensor(sensorIzquierda);
  dAtras     = leerSensor(sensorAtras);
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
  }
  else if (hayRival(dDerecha)) {
    GDERECHA();
  }
  else if (hayRival(dIzquierda)) {
    GIZQUIERDA();
  }
  else if (hayRival(dAtras)) {
    GDERECHA(); 
  }
  else {
    ATACAR();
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
  IniciarVLX();
  LeerQTR();
  LeerVLX();
  MostrarQTR();
  MostrarVLX();

  Serial.println("Esperando boton...");
  while (digitalRead(PULSADOR) == HIGH);
  unsigned long inicio = millis();
  delay(50);

  // 5 segundos leyendo sensores, motores quietos
  while (millis() - inicio < 5000) {
    LeerVLX();
    LeerQTR();
    MostrarVLX();
    MostrarQTR();
  }
  Serial.println("Iniciando!");
  AccionInicial(); 
}

void loop() {

}