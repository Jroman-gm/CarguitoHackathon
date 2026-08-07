#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

//------------- L298N IZQUIERDO  drivers-------------
const int IN1 = 26;
const int IN2 = 27;
const int IN3 = 14;
const int IN4 = 12;

//------------- L298N DERECHO estos son los drivers maestro --------------
const int IN5 = 18;
const int IN6 = 19;
const int IN7 = 5;
const int IN8 = 17;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("CarroVozESP32");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(IN5, OUTPUT);
  pinMode(IN6, OUTPUT);
  pinMode(IN7, OUTPUT);
  pinMode(IN8, OUTPUT);

  detener();
  Serial.println("Sistema listo. Esperando conexion...");
}

void loop() {
  if (SerialBT.available()) {
    char comando = SerialBT.read();

    Serial.print("Comando recibido: ");
    Serial.println(comando);

    switch (comando) {
      case 'A':
        avanzar();
        break;

      case 'B':
        atras();
        break;

      case 'D':
        derecha();
        break;

      case 'I':
        izquierda();
        break;

      case 'S':
        detener();
        break;
    }
  }
}

// ================= Comandos y pos el movimiento =================

void avanzar() {
  Serial.println(">>> ACCION: Avanzando hacia adelante");

  // Lado izquierdo
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Lado derecho
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);
}

void atras() {
  Serial.println(">>> ACCION: Dando marcha atras");

  // Lado izquierdo
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  // Lado derecho
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, HIGH);
}

void derecha() {
  Serial.println(">>> ACCION: Girando a la derecha");

  // Lado izquierdo empuja hacia adelante
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  // Lado derecho se apaga
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, LOW);

  delay(2500);
  detener();
}

void izquierda() {
  Serial.println(">>> ACCION: Girando a la izquierda");

  // Lado izquierdo se apaga
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  // Lado derecho empuja hacia adelante
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, HIGH);
  digitalWrite(IN8, LOW);

  delay(2500);
  detener();
}

void detener() {
  Serial.println(">>> ACCION: Motores detenidos");

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  digitalWrite(IN5, LOW);
  digitalWrite(IN6, LOW);
  digitalWrite(IN7, LOW);
  digitalWrite(IN8, LOW);
}
