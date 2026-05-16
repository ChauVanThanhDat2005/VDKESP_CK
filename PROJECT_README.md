# ESP32 Color Sorting System - Updated Project

## Project Overview

This is an embedded ESP32 system that detects colors using an RGB color sensor (TCS230/TCS3200) and controls servo motors for sorting products by color. The system includes:

- **Color Sensor**: TCS230 with white/black calibration
- **Servo Motors**: 2x servos for sorting and conveyor control
- **WiFi Connectivity**: Real-time data streaming via WebSocket
- **Web Interface**: Modern responsive UI for monitoring and control
- **Live Data Visualization**: Real-time RGB charts and color detection

## Hardware Connections

### Color Sensor (TCS230/TCS3200)
| Sensor Pin | ESP32 Pin | Purpose |
|-----------|-----------|---------|
| S0 | GPIO 18 | Frequency scaling |
| S1 | GPIO 19 | Frequency scaling |
| S2 | GPIO 21 | Color filter select |
| S3 | GPIO 22 | Color filter select |
| OUT | GPIO 23 | Sensor output |
| VCC | 5V | Power |
| GND | GND | Ground |

### Servo Motors
| Servo | ESP32 Pin | Purpose |
|-------|-----------|---------|
| Servo 1 | GPIO 13 | Product sorter |
| Servo 2 | GPIO 12 | Conveyor belt |

## Software Setup

### 1. Configure WiFi Credentials
Edit `src/main.cpp` (lines 16-17):
```cpp
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";
```

### 2. Build and Upload
```bash
# Using VS Code PlatformIO extension
# Or via terminal:
pio run -t upload
```

### 3. Access Web Interface
1. Upload the SPIFFS filesystem with `pio run -t uploadfs`
2. Find ESP32 IP from serial monitor
3. Open browser: `http://ESP32_IP`

## System Features

### Calibration
- **White Calibration**: Calibrate sensor against white surface
- **Black Calibration**: Calibrate sensor against black surface
- Normalized RGB values (0-100%) for accurate color detection

### Color Detection
The system detects three colors based on normalized RGB values:
- **RED**: Low red value (<50 typically)
- **GREEN**: Low green value (<50 typically)
- **BLUE**: Low blue value (<50 typically)

### Automatic Sorting
When a color is detected, the sorter servo moves to corresponding position:
- RED → Servo to 20°
- GREEN → Servo to 60°
- BLUE → Servo to 100°

### Conveyor Control
The conveyor servo rotates in a cycle:
1. Start at 0°
2. Move to 90° (move product forward)
3. Move to 180° (release product)

## Web Interface Controls

| Control | Function |
|---------|----------|
| **Calibrate White** | Set white reference point |
| **Calibrate Black** | Set black reference point |
| **START** | Begin color detection and sorting |
| **STOP** | Stop the system |
| **Color Display** | Live detected color with color box |
| **RGB Chart** | Real-time RGB value visualization |

## Serial Monitor Output

The ESP32 logs detailed information:
```
Color Sensor initialized
Servos initialized
Connecting to WiFi: YOUR_WIFI
WiFi connected! IP: 192.168.1.100
White calibration - R: 50 G: 45 B: 48
Black calibration - R: 1000 G: 980 B: 1050
Raw RGB - R: 200 G: 900 B: 950
Normalized - R%: 45.2 G%: 12.5 B%: 89.3
Detected color: BLUE
Sorting BLUE - Servo to 100°
```

## Troubleshooting

### WiFi Connection Issues
- Verify SSID and password are correct
- Check if ESP32 is in range
- Monitor serial output for connection status

### Color Detection Not Working
1. **Poor calibration**: Re-run white and black calibration
2. **Sensor dirty**: Clean sensor lens
3. **Lighting**: Ensure consistent lighting conditions
4. **Pin conflicts**: Verify GPIO pins don't conflict with other devices

### Web Interface Not Loading
1. Check if SPIFFS is uploaded: `pio run -t uploadfs`
2. Find ESP32 IP from serial monitor
3. Clear browser cache
4. Try `http://ESP32_IP/index.html`

### Servo Not Moving
- Verify servo power supply (5V)
- Check GPIO pin connections
- Ensure servos are properly attached

## Performance Tuning

### Sensor Reading Accuracy
Adjust delays in `color_sensor.cpp`:
```cpp
delay(50);  // Increase for more stable readings
```

### Color Thresholds
Modify color detection logic in `color_sensor.cpp` `readColor()` function:
```cpp
if(data.r < data.g && data.r < data.b) {
    data.detectedColor = "RED";
}
```

### Servo Response Time
Adjust delays in `servo_control.cpp`:
```cpp
delay(1000);  // Time to move product
```

## Project Structure

```
ColorSensorESP32/
├── platformio.ini              # PlatformIO configuration
├── include/
│   ├── color_sensor.h          # Sensor interface
│   ├── servo_control.h         # Servo interface
│   ├── wifi_manager.h          # WiFi interface
│   ├── websocket_handler.h     # WebSocket interface
│   └── config.h                # Pin definitions
├── src/
│   ├── main.cpp                # Main application
│   ├── color_sensor.cpp        # Sensor implementation
│   ├── servo_control.cpp       # Servo implementation
│   ├── wifi_manager.cpp        # WiFi implementation
│   └── websocket_handler.cpp   # WebSocket implementation
├── data/
│   ├── index.html              # Web UI
│   ├── app.js                  # WebSocket client
│   └── style.css               # Styling
└── test/
```

## Dependencies

All dependencies are defined in `platformio.ini`:
- **AsyncTCP**: For WebSocket support
- **ESP Async WebServer**: Async web server
- **ArduinoJson**: JSON serialization
- **ESP32Servo**: Servo PWM control

## Notes

- The system enters setup calibration automatically on startup
- WebSocket connection automatically reconnects if dropped
- Chart displays last 20 data points for performance
- All times are in milliseconds (delay values)
- Serial monitor runs at 115200 baud

## License

This project uses open-source libraries. Refer to library documentation for license information.
