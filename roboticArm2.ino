#include <Servo.h>

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

String incoming = "";

// Servo pins
int basePin = 4;
int shoulderPin = 5;
int elbowPin = 6;
int gripperPin = 10;

// Ultrasonic pins
int trigPin = 7;
int echoPin = 8;

int homeBase = 145;
int bioPos = 100;
int nonBioPos = 170;

void setup() {

  Serial.begin(9600);

  baseServo.attach(basePin);
  shoulderServo.attach(shoulderPin);
  elbowServo.attach(elbowPin);
  gripperServo.attach(gripperPin);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  homePosition();
}

void loop() {

  float distance = getDistance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance <= 15) {

    if (Serial.available()) {

      incoming = Serial.readStringUntil('\n');
      incoming.trim();

      Serial.print("Received: ");
      Serial.println(incoming);

      if (incoming.equalsIgnoreCase("biodegradable")) {
        Serial.println("Moving LEFT (BIO)");
        sortBio();
      }
      else if (incoming.equalsIgnoreCase("non_biodegradable")) {
        Serial.println("Moving RIGHT (NON-BIO)");
        sortNonBio();
      }

      while (Serial.available()) {
        Serial.read();
      }
    }
  }
}

//ULTRASONIC FUNCTION

float getDistance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);

  float distance = duration * 0.034 / 2;

  return distance;
}

void homePosition() {
  baseServo.write(homeBase);
  shoulderServo.write(140);
  elbowServo.write(180);
  gripperServo.write(155);
  delay(2000);
}

void pickObject() {
  shoulderServo.write(140);
  elbowServo.write(180);
  delay(1000);

  gripperServo.write(140);
  delay(1000);

  gripperServo.write(155);
  delay(1000);
}

void liftObject() {
  shoulderServo.write(170);
  elbowServo.write(170);
  delay(1000);
}

void dropObject() {
  gripperServo.write(140);
  delay(1000);
}

void sortBio() {
  pickObject();
  liftObject();

  baseServo.write(bioPos);
  delay(1500);

  dropObject();
  delay(1500);
  baseServo.write(145);
  delay(1500);
  homePosition();
}

void sortNonBio() {
  pickObject();
  liftObject();

  baseServo.write(nonBioPos);
  delay(1500);

  dropObject();
  delay(1500);
  baseServo.write(145);
  delay(1500);
  homePosition();
}