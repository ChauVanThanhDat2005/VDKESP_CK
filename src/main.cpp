#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include <SPIFFS.h>

#include "color_sensor.h"
#include "servo_control.h"
#include "wifi_manager.h"
#include "websocket_handler.h"

const char* ssid = "Dat";
const char* password = "87654321";

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

extern bool systemRunning;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("\n\nStarting Color Sorting System...");

    // Initialize sensors and servos
    initColorSensor();
    initServo();

    // Initialize WiFi
    if(!initWiFi(ssid, password)) {
        Serial.println("WiFi failed, check credentials");
    }

    // Initialize SPIFFS for web files
    if(!SPIFFS.begin(true)) {
        Serial.println("SPIFFS Mount Failed");
        return;
    }

    // Setup WebSocket handler
    ws.onEvent(onEvent);
    server.addHandler(&ws);

    // Serve static files from SPIFFS
    server.serveStatic("/", SPIFFS, "/")
        .setDefaultFile("index.html");

    server.begin();

    Serial.println("Web server started");

    // Perform calibration
    Serial.println("\nPerforming color calibration...");
    readWhite();
    delay(100);
    readBlack();

    Serial.println("Setup complete!");
}

void loop() {

    if(systemRunning) {

        moveConveyor();

        ColorData data = readColor();

        notifyClients(data);

        sortProduct(data.detectedColor);

        delay(500);
    }

    delay(10);
}