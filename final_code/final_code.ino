#include <Servo.h>
Servo servoX;
Servo servoY;
int anguloX = 90;
int anguloY = 90;
int directionX = 1;
int directionY = 1;
int paso = 10;
bool eixoX = true;
float potenciaAnterior;

float lerPotenciaFake()
{
  static float potenciaFake = 0;
  potenciaFake += 0.1;
  return potenciaFake;
}

float potenciaB()
{
  float somaPotencia = 0.0;
  for(int i = 0; i < 10; i++)
  {
    int rawB = analogRead(A1);
    float VB = rawB * (5.0/1023.0);
    VB = VB*2.0;
    somaPotencia += VB;
    delay(5);
    Serial.print(" | VB = ");
    Serial.println(VB, 4);
  }
  return somaPotencia / 10.0;
}

float lerPotencia()
{
  float somaPotencia = 0.0;
  for(int i = 0; i < 10; i++)
  {
    int rawA = analogRead(A0);
    int rawB = analogRead(A1);
    float VA = rawA * (5.0/1023.0);
    float VB = rawB * (5.0/1023.0);
    VA = VA*2.0;
    VB = VB*2.0;
    float corrente = VA - VB;
    float potencia = VA * corrente;
    somaPotencia += potencia;
    delay(5);
    Serial.print("rawA = "); Serial.print(rawA);
    Serial.print(" | rawB = "); Serial.print(rawB);
    Serial.print(" | VA = "); Serial.print(VA, 4);
    Serial.print(" | VB = "); Serial.println(VB, 4);
  }
  return somaPotencia / 10.0;
}

void setup()
{
  Serial.begin(9600);
  servoX.attach(9);
  servoY.attach(10);
  servoX.write(anguloX);
  servoY.write(anguloY);
  delay(1000);
  potenciaAnterior = lerPotencia();
}

void loop()
{
  float potenciaNova;
  if(eixoX)
  {
    anguloX += directionX * paso;
    servoX.write(anguloX);
    delay(800);
    potenciaNova = lerPotencia();
    if(potenciaNova > potenciaAnterior)
    {
      potenciaAnterior = potenciaNova;
    }
    else
    {
      anguloX -= directionX * paso;
      servoX.write(anguloX);
      directionX *= -1;
    }
  }
  else
  {
    anguloY += directionY * paso;
    servoY.write(anguloY);
    delay(800);
    potenciaNova = lerPotencia();
    if(potenciaNova > potenciaAnterior)
    {
      potenciaAnterior = potenciaNova;
    }
    else
    {
      anguloY -= directionY * paso;
      servoY.write(anguloY);
      directionY *= -1;
    }
  }
  if(anguloX > 170) { anguloX = 170; directionX = -1; }
  if(anguloX < 10)  { anguloX = 10;  directionX = 1;  }
  if(anguloY > 170) { anguloY = 170; directionY = -1; }
  if(anguloY < 10)  { anguloY = 10;  directionY = 1;  }
  eixoX = !eixoX;
  Serial.print("Potencia: "); Serial.print(potenciaAnterior);
  Serial.print(" | X: "); Serial.print(anguloX);
  Serial.print(" | Y: "); Serial.println(anguloY);
  delay(800);
}
