#include <Arduino.h>
#include "color_sensor.h"
#include "config.h"

// Calibration values
int whiteR, whiteG, whiteB;
int blackR, blackG, blackB;

void initColorSensor() {

    pinMode(S0, OUTPUT);
    pinMode(S1, OUTPUT);
    pinMode(S2, OUTPUT);
    pinMode(S3, OUTPUT);

    pinMode(sensorOut, INPUT);

    // Set frequency scaling to 20%
    digitalWrite(S0, HIGH);
    digitalWrite(S1, LOW);

    Serial.println("Color Sensor initialized");
}

void readWhite() {
    // Read white reference values
    digitalWrite(S2, LOW);
    digitalWrite(S3, LOW);
    whiteR = pulseIn(sensorOut, LOW);
    delay(50);

    digitalWrite(S2, HIGH);
    digitalWrite(S3, HIGH);
    whiteG = pulseIn(sensorOut, LOW);
    delay(50);

    digitalWrite(S2, LOW);
    digitalWrite(S3, HIGH);
    whiteB = pulseIn(sensorOut, LOW);
    delay(50);

    Serial.print("White calibration - R: ");
    Serial.print(whiteR);
    Serial.print(" G: ");
    Serial.print(whiteG);
    Serial.print(" B: ");
    Serial.println(whiteB);
}

void readBlack() {
    // Read black reference values
    digitalWrite(S2, LOW);
    digitalWrite(S3, LOW);
    blackR = pulseIn(sensorOut, LOW);
    delay(50);

    digitalWrite(S2, HIGH);
    digitalWrite(S3, HIGH);
    blackG = pulseIn(sensorOut, LOW);
    delay(50);

    digitalWrite(S2, LOW);
    digitalWrite(S3, HIGH);
    blackB = pulseIn(sensorOut, LOW);
    delay(50);

    Serial.print("Black calibration - R: ");
    Serial.print(blackR);
    Serial.print(" G: ");
    Serial.print(blackG);
    Serial.print(" B: ");
    Serial.println(blackB);
}

ColorData readColor() {

    ColorData data;

    // Read raw RGB values
    digitalWrite(S2, LOW);
    digitalWrite(S3, LOW);
    data.r = pulseIn(sensorOut, LOW);
    delay(50);

    digitalWrite(S2, HIGH);
    digitalWrite(S3, HIGH);
    data.g = pulseIn(sensorOut, LOW);
    delay(50);

    digitalWrite(S2, LOW);
    digitalWrite(S3, HIGH);
    data.b = pulseIn(sensorOut, LOW);
    delay(50);

    Serial.print("Raw RGB - R: ");
    Serial.print(data.r);
    Serial.print(" G: ");
    Serial.print(data.g);
    Serial.print(" B: ");
    Serial.println(data.b);

    // Normalize RGB values to 0-100 scale
    data.rNorm = 100.0 * (whiteR - data.r) / (whiteR - blackR);
    data.gNorm = 100.0 * (whiteG - data.g) / (whiteG - blackG);
    data.bNorm = 100.0 * (whiteB - data.b) / (whiteB - blackB);

    // Constrain to 0-100 range
    data.rNorm = constrain(data.rNorm, 0, 100);
    data.gNorm = constrain(data.gNorm, 0, 100);
    data.bNorm = constrain(data.bNorm, 0, 100);

    Serial.print("Normalized - R%: ");
    Serial.print(data.rNorm);
    Serial.print(" G%: ");
    Serial.print(data.gNorm);
    Serial.print(" B%: ");
    Serial.println(data.bNorm);

    // Color detection logic
    if(data.r < data.g && data.r < data.b) {
        data.detectedColor = "RED";
    }
    else if(data.g < data.r && data.g < data.b) {
        data.detectedColor = "GREEN";
    }
    else if(data.b < data.r && data.b < data.g) {
        data.detectedColor = "BLUE";
    }
    else {
        data.detectedColor = "UNKNOWN";
    }

    Serial.println("Detected color: " + data.detectedColor);

    return data;
}