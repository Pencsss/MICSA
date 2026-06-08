#include <Arduino.h>

void setup() {
  Serial.begin(9600);
  Serial.println("=== Teste Leitura Potencia ===");
  Serial.println("Nó A (pré-shunt) → A0 | Nó B (pós-shunt) → A1");
  Serial.println("--------------------------------------");
}

void loop() {
  float VA = analogRead(A0) * (5.0 / 1023.0) * 2.0;
  float VB = analogRead(A1) * (5.0 / 1023.0) * 2.0;
  float corrente = VA - VB;
  if (corrente < 0) corrente = 0;
  float potencia = VA * corrente;

  Serial.print("VA="); Serial.print(VA, 3);
  Serial.print("V  VB="); Serial.print(VB, 3);
  Serial.print("V  I="); Serial.print(corrente, 3);
  Serial.print("A  P="); Serial.print(potencia, 3);
  Serial.println("W");

  delay(500);
}
