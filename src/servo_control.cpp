#include <Arduino.h>
#include <ESP32Servo.h>
#include "config.h"

Servo sorterServo;
Servo conveyorServo;

void initServo() {

    sorterServo.attach(SERVO_SORTER);
    conveyorServo.attach(SERVO_CONVEYOR);

    sorterServo.write(0);
    conveyorServo.write(0);

    Serial.println("Servos initialized");
}

void sortProduct(String color) {

    if(color == "RED") {
        sorterServo.write(20);
        Serial.println("Sorting RED - Servo to 20°");
    }
    else if(color == "GREEN") {
        sorterServo.write(60);
        Serial.println("Sorting GREEN - Servo to 60°");
    }
    else if(color == "BLUE") {
        sorterServo.write(100);
        Serial.println("Sorting BLUE - Servo to 100°");
    }
    else {
        sorterServo.write(0);
        Serial.println("Unknown color - Servo to 0°");
    }
}

void moveConveyor() {

    conveyorServo.write(0);
    delay(1000);

    conveyorServo.write(90);
    delay(3000);

    conveyorServo.write(180);
    delay(1000);
}