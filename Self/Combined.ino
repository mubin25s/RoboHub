#include <Servo.h>
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11

#define SOIL A0
#define RAIN A1
#define GAS A2

#define TRIG 3
#define ECHO 4

#define SERVO_PIN 5

#define IN1 8
#define IN2 7
#define IN3 12
#define IN4 11

DHT dht(DHTPIN, DHTTYPE);
Servo servo;

void checkDHT() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  Serial.print("Temperature: ");
  Serial.println(temperature);
  Serial.print("Humidity: ");
  Serial.println(humidity);
}

void checkRain() {
  int rainValue = analogRead(RAIN);
  Serial.println(rainValue < 500 ? "It's Wet" : "It's Dry");
}

void checkSoil() {
  int soilValue = analogRead(SOIL);
  Serial.println(soilValue < 400 ? "It's Wet" : "It's Dry");
}

void checkGas() {
  int gasValue = analogRead(GAS);
  Serial.println(gasValue > 600 ? "Smoke Detected" : "No Smoke");
}

int checkDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);
  return (duration / 2) / 29.1;
}

void setMotors(int a, int b, int c, int d) {
  digitalWrite(IN1, a);
  digitalWrite(IN2, b);
  digitalWrite(IN3, c);
  digitalWrite(IN4, d);
}

void forward() {
  setMotors(HIGH, LOW, HIGH, LOW);
}

void stopCar() {
  setMotors(LOW, LOW, LOW, LOW);
}

void left() {
  setMotors(LOW, HIGH, HIGH, LOW);
}

void right() {
  setMotors(HIGH, LOW, LOW, HIGH);
}

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(SOIL, INPUT);
  pinMode(RAIN, INPUT);
  pinMode(GAS, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  dht.begin();

  servo.attach(SERVO_PIN);
  servo.write(90);
}

void loop() {
  checkDHT();
  checkRain();
  checkSoil();
  checkGas();

  int distance = checkDistance();

  if (distance > 15) {
    forward();
  }
  else {
    stopCar();

    servo.write(150);
    delay(300);
    int leftDistance = checkDistance();

    servo.write(30);
    delay(300);
    int rightDistance = checkDistance();

    servo.write(90);

    if (leftDistance > rightDistance)
      left();
    else
      right();

    delay(400);
  }
}