#include <Arduino.h>
#include "Arduino_LED_Matrix.h"
#include <Stepper.h>

#define B_red     A0
#define B_green   A1
#define B_blue    A2
#define B_white   A3
#define B_black   A4

String sortingColor = "none";
bool start = 1;

//stepper motors
const int stepsRev = 2048;
const int motorRPM =  10;
Stepper motor(stepsRev, 8, 10, 9, 11);

ArduinoLEDMatrix matrix;

//led matrix frames:
byte redFrame[8][12] = {
  { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
byte blueFrame[8][12] = {
  { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
byte greenFrame[8][12] = {
  { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
byte whiteFrame[8][12] = {
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 },
  { 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 },
  { 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0 },
  { 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};
byte blackFrame[8][12] = {
  { 0, 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0 },
  { 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0 },
  { 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0 },
  { 0, 1, 1, 1, 0, 0, 1, 1, 0, 0, 0, 0 },
  { 0, 1, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0 },
  { 0, 1, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0 },
  { 0, 1, 1, 1, 0, 0, 1, 0, 0, 1, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

void setup() {
  // put your setup code here, to run once:

  motor.setSpeed(motorRPM);
  pinMode(D8, OUTPUT);
  pinMode(D9, OUTPUT);
  pinMode(D10, OUTPUT);
  pinMode(D11, OUTPUT);

  pinMode(B_red, INPUT_PULLUP);
  pinMode(B_green, INPUT_PULLUP);
  pinMode(B_blue, INPUT_PULLUP);
  pinMode(B_white, INPUT_PULLUP);
  pinMode(B_black, INPUT_PULLUP);

  matrix.begin();

  Serial.begin(115200);   // USB Serial Monitor
  Serial1.begin(115200);  // Hardware UART on Pins D0 (RX) and D1 (TX)
  Serial1.setTimeout(100);
}


void loop() {
  // put your main code here, to run repeatedly:
  if (start){
    if(!digitalRead(B_red)){
      matrix.renderBitmap(redFrame, 8, 12);

      //check for second press
      if(sortingColor == "red"){
        start = 0;
      }else{
        sortingColor = "red";
      }
    } else if(!digitalRead(B_blue)){
      matrix.renderBitmap(blueFrame, 8, 12);

      //check for second press
      if(sortingColor == "blue"){
        start = 0;
      }else{
        sortingColor = "blue";
      }
    } else if(!digitalRead(B_green)){
      matrix.renderBitmap(greenFrame, 8, 12);

      //check for second press
      if(sortingColor == "green"){
        start = 0;
      }else{
        sortingColor = "green";
      }
    }else if(!digitalRead(B_white)){
      matrix.renderBitmap(whiteFrame, 8, 12);

      //check for second press
      if(sortingColor == "white"){
        start = 0;
      }else{
        sortingColor = "white";
      }
    } else if(!digitalRead(B_black)){
      matrix.renderBitmap(blackFrame, 8, 12);

      //check for second press
      if(sortingColor == "black"){
        start = 0;
      }else{
        sortingColor = "black";
      }
    }
    delay(400);
  }
  else{
  //clear the Rx channel
  while (Serial1.available() > 0) {
    Serial1.read();
  }

  //while(digitalRead(B_red)){}
  Serial1.println("SNAP");
  Serial.println("[Uno R4 -> ESP32-CAM] Sent: SNAP");

  // Wait for first byte to arrive
  unsigned long startWait = millis();
  while (Serial1.available() == 0 && (millis() - startWait < 1500)) {}

  if (Serial1.available() > 0) {
  String line = Serial1.readStringUntil('\n');
  line.trim();

  unsigned int r, g, b, rp, gp, bp;
  // sscanf returns the count of successfully parsed items
  if (sscanf(line.c_str(), "%u,%u,%u,%u,%u,%u", &r, &g, &b, &rp, &gp, &bp) == 6) {
    uint8_t red = (uint8_t)r;
    uint8_t green = (uint8_t)g;
    uint8_t blue = (uint8_t)b;
    uint8_t redPeak = (uint8_t)rp;
    uint8_t greenPeak = (uint8_t)gp;
    uint8_t bluePeak = (uint8_t)bp;

    Serial.print("avg: ");
    Serial.print(red);
    Serial.print(", ");
    Serial.print(green);
    Serial.print(", ");
    Serial.print(blue);
    Serial.print(", Peak: ");
    Serial.print(redPeak);
    Serial.print(", ");
    Serial.print(greenPeak);
    Serial.print(", ");
    Serial.println(bluePeak);

    String cardColor;
    //division using floats to allow for proper division
    float gOverR = (red > 0) ? (float)green / red : 0.0;
    float bOverG = (green > 0) ? (float)blue / green : 0.0;
    if(gOverR < 1.05){cardColor = "red";}
    else if(gOverR > 1.19 && bOverG > 0.45){cardColor = "blue";}
    else if(gOverR > 1.19 && bOverG <= 0.45){cardColor = "green";}
    else if (redPeak - (1.25 * bluePeak) >= 74){cardColor = "white";}
    else{cardColor = "black";}

    Serial.println(cardColor);
    if (cardColor == sortingColor) {
    motor.step(2048);
  } else {
    motor.step(-2048);
  }
  }
  
}

delay(5000);
  }
}
