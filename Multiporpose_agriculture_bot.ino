#include <ESP8266_ISR_Servo.h>
#include <ESP8266_ISR_Servo.hpp>

#define BLYNK_TEMPLATE_ID "TMPL3fl774gd-"
#define BLYNK_TEMPLATE_NAME "Quickstart Template"

// Include the library files
#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <Servo.h> // Include Servo library

// Define motor pins
#define ENA D0
#define IN1 D1
#define IN2 D2
#define IN3 D3
#define IN4 D4
#define ENB D5
#define PUMP_PIN D6 // Pump motor relay pin

// Variables for Blynk widget values
int x = 50;
int y = 50;
int Speed;
int pumpState = 0; // To track pump state (0 = OFF, 1 = ON)

// Servo motor setup
Servo myServo;        // Create a Servo object
int pos = 0;          // Initial position
bool increasing = true; // Direction flag

// Blynk authentication and WiFi credentials
char auth[] = "EL2LUFtj5LgPgXqKh0LC_cICXmeT3EH3";
char ssid[] = "IQOO Z3 5G";
char pass[] = "MMMMMMMM";
bool servoActive = false;  // Servo motor starts OFF



void setup() {
  Serial.begin(9600);

  // Set motor pins as output
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Set pump pin as output
 pinMode(PUMP_PIN, OUTPUT);
digitalWrite(PUMP_PIN, LOW);  // Ensure pump is OFF initially

  // Initialize servo motor
  myServo.attach(D7); // Attach the servo to pin D7

  // Initialize Blynk
  Blynk.begin(auth, ssid, pass, "blynk.cloud", 80);
}

// Get joystick values
BLYNK_WRITE(V0) { x = param[0].asInt(); }
BLYNK_WRITE(V1) { y = param[0].asInt(); }
// Get slider value for speed
BLYNK_WRITE(V2) { Speed = param.asInt(); }
// Get pump control value
BLYNK_WRITE(V3) {
  pumpState = param.asInt();
  digitalWrite(PUMP_PIN, pumpState);
  if (pumpState == 1) {
    Serial.println("Pump ON");
  } else {
    Serial.println("Pump OFF");
  }
}

// Car control logic
void smartcar() {
  if (y > 70) {
    carForward();
    Serial.println("carForward");
  } else if (y < 30) {
    carBackward();
    Serial.println("carBackward");
  } else if (x < 30) {
    carLeft();
    Serial.println("carLeft");
  } else if (x > 70) {
    carRight();
    Serial.println("carRight");
  } else if (x < 70 && x > 30 && y < 70 && y > 30) {
    carStop();
    Serial.println("carStop");
  }
}

// Servo motor control
void controlServo() {
  if (increasing) {
    pos += 10; // Increase position in larger steps for faster rotation
    if (pos >= 270) {  // Rotate up to 270°
      pos = 270;         // Cap position at 270°
      increasing = false; // Reverse direction
    }
  } else {
    pos -= 10; // Decrease position in larger steps for faster rotation
    if (pos <= 0) {    // Rotate back to 0°
      pos = 0;           // Cap position at 0°
      increasing = true; // Reverse direction
    }
  }

  // Adjust the PWM signal for 0-270°
  int pulseWidth = map(pos, 0, 270, 500, 2500); // Map 0-270° to 500-2500 µs
  myServo.writeMicroseconds(pulseWidth);       // Send the pulse width to the servo
  delay(10); // Minimal delay for smoother operation
}


// Servo ON/OFF control from Blynk button V4
BLYNK_WRITE(V4) {
  servoActive = (param.asInt() == 1);
  Serial.println(servoActive ? "Servo ON" : "Servo OFF");
}


void loop() {
  Blynk.run();
  smartcar();

  if (servoActive) {
    controlServo();
  }
}


// Motor movement functions
void carForward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carBackward() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carLeft() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void carRight() {
  analogWrite(ENA, Speed);
  analogWrite(ENB, Speed);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void carStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}