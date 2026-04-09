#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

RF24 radio(7, 8);               // CE, CSN
const byte address[6] = "1Node";

// Joystick pins
const int joyXPin = A0;
const int joyYPin = A1;
const int joySWPin = 2;

// Extra buttons
const int stopPin = 3;
const int cameraPin = 4;

struct JoystickData {
  int x;
  int y;
  byte sw;
  byte stopBtn;
  byte cameraBtn;
};

JoystickData data;

// --- STOP LONG PRESS VARIABLES ---
unsigned long stopPressStart = 0;
bool stopActive = false;

void setup() {
  Serial.begin(9600);

  pinMode(joySWPin, INPUT_PULLUP);   
  pinMode(stopPin, INPUT_PULLUP);    
  pinMode(cameraPin, INPUT_PULLUP);  

  if (!radio.begin()) {
    Serial.println("Radio hardware not responding!");
    while (1);
  }

  radio.setPALevel(RF24_PA_LOW);
  radio.openWritingPipe(address);
  radio.stopListening();

  Serial.println("Joystick transmitter starting...");
}

void loop() {
  data.x = analogRead(joyXPin);         
  data.y = analogRead(joyYPin);         
  data.sw = digitalRead(joySWPin);      

  // --- STOP BUTTON LONG PRESS LOGIC ---
  int stopReading = digitalRead(stopPin);

  if (stopReading == LOW) {  // button pressed
    if (stopPressStart == 0) {
      stopPressStart = millis();
    }

    if (millis() - stopPressStart >= 3000) {
      stopActive = true;
    }
  } else {
    stopPressStart = 0;
    stopActive = false;
  }

  data.stopBtn = stopActive ? 0 : 1;

  // CAMERA BUTTON (normal press)
  data.cameraBtn = digitalRead(cameraPin);

  bool ok = radio.write(&data, sizeof(data));

  Serial.print("X: ");
  Serial.print(data.x);
  Serial.print("  Y: ");
  Serial.print(data.y);
  Serial.print("  SW: ");
  Serial.print(data.sw);
  Serial.print("  STOP: ");
  Serial.print(data.stopBtn);
  Serial.print("  CAM: ");
  Serial.print(data.cameraBtn);

  if (ok) {
    Serial.println("  | Sent OK"); 
  } else {
    Serial.println("  | Send failed");
  }

  delay(50);
}