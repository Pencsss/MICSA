#include <Servo.h>

Servo servoTeste;

// Muda para 10 para testar o servo de cima (elevação)
const int PINO_SERVO = 9;

void setup() {
  Serial.begin(9600);
  servoTeste.attach(PINO_SERVO);

  // Começa no centro
  servoTeste.write(90);
  Serial.println("Servo no centro (90 graus)");
  delay(2000);
}

void loop() {
  // Vai para a esquerda
  Serial.println("A mover para 45 graus...");
  servoTeste.write(45);
  delay(2000);

  // Volta ao centro
  Serial.println("A mover para 90 graus...");
  servoTeste.write(90);
  delay(2000);

  // Vai para a direita
  Serial.println("A mover para 135 graus...");
  servoTeste.write(135);
  delay(2000);

  // Volta ao centro
  Serial.println("A mover para 90 graus...");
  servoTeste.write(90);
  delay(2000);
}
