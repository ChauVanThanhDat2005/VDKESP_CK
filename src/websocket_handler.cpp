#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>
#include "websocket_handler.h"
#include "color_sensor.h"
#include "servo_control.h"

bool systemRunning = false;
extern AsyncWebSocket ws;

void notifyClients(ColorData data) {

    StaticJsonDocument<300> json;

    json["r"] = data.r;
    json["g"] = data.g;
    json["b"] = data.b;
    json["rNorm"] = (float)data.rNorm;
    json["gNorm"] = (float)data.gNorm;
    json["bNorm"] = (float)data.bNorm;
    json["color"] = data.detectedColor;

    String response;
    serializeJson(json, response);

    ws.textAll(response);
}

void handleWebSocketMessage(String msg) {

    Serial.print("WebSocket message: ");
    Serial.println(msg);

    if(msg == "START") {
        systemRunning = true;
        Serial.println("System started");
    }
    else if(msg == "STOP") {
        systemRunning = false;
        Serial.println("System stopped");
    }
    else if(msg == "CALIBRATE_WHITE") {
        readWhite();
        Serial.println("White calibration completed");
    }
    else if(msg == "CALIBRATE_BLACK") {
        readBlack();
        Serial.println("Black calibration completed");
    }
}

void onEvent(AsyncWebSocket *server,
             AsyncWebSocketClient *client,
             AwsEventType type,
             void *arg,
             uint8_t *data,
             size_t len) {

    if(type == WS_EVT_DATA) {

        String msg = "";

        for(size_t i = 0; i < len; i++) {
            msg += (char)data[i];
        }

        handleWebSocketMessage(msg);
    }
}

void initWebSocket(AsyncWebServer& server) {
    // WebSocket handler would be setup in main.cpp
    Serial.println("WebSocket initialized");
}
