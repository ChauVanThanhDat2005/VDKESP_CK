#pragma once

struct ColorData {
    int r;
    int g;
    int b;
    float rNorm;
    float gNorm;
    float bNorm;
    String detectedColor;
};

extern int whiteR, whiteG, whiteB;
extern int blackR, blackG, blackB;

void initColorSensor();
void readWhite();
void readBlack();
ColorData readColor();