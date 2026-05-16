#pragma once
#include <ArduinoJson.h>
#include "color_sensor.h"

void initWebSocket(AsyncWebServer& server);
void notifyClients(ColorData data);
void handleWebSocketMessage(String msg);
void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len);
extern bool systemRunning;
extern AsyncWebSocket ws;