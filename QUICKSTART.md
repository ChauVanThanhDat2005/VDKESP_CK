# Quick Start Guide - ESP32 Color Sorter

## Prerequisites
- VS Code with PlatformIO extension
- ESP32 dev board (DOIT DevKit v1)
- TCS230 color sensor
- 2x servo motors
- USB cable for upload

## 5-Minute Setup

### Step 1: Configure WiFi (30 seconds)
Edit line 16-17 in `src/main.cpp`:
```cpp
const char* ssid = "YOUR_WIFI";        // Your WiFi network name
const char* password = "YOUR_PASSWORD"; // Your WiFi password
```

### Step 2: Build Firmware (2 minutes)
```bash
# In VS Code terminal:
pio run
```

### Step 3: Upload to ESP32 (1 minute)
```bash
# Connect ESP32 via USB
pio run -t upload
```

### Step 4: Upload Web Files (1 minute)
```bash
# Build and upload SPIFFS filesystem
pio run -t uploadfs
```

### Step 5: Access Web Interface (30 seconds)
1. Open serial monitor: `pio device monitor`
2. Find the line: `WiFi connected! IP: 192.168.X.X`
3. Open browser: `http://192.168.X.X`

## Using the System

### Initial Setup
1. **Calibrate Colors**: 
   - Click "Calibrate White" when white surface is in front of sensor
   - Click "Calibrate Black" when black surface is in front of sensor

2. **Verify Connection**:
   - Status should show "Connected" in green

### Running
1. Place first product on conveyor
2. Click "START" button
3. Conveyor moves product in front of sensor
4. Color is detected and product sorted
5. Repeat for next product

### Monitoring
- **Color Display**: Shows detected color in real-time
- **RGB Chart**: Visualizes sensor readings
- **Sensor Data**: Raw and normalized values

## Troubleshooting Quick Fixes

| Issue | Solution |
|-------|----------|
| Can't upload | Check USB cable, select correct COM port |
| No WiFi | Verify SSID/password, check credentials in code |
| Web page won't load | Upload SPIFFS: `pio run -t uploadfs` |
| Color detection wrong | Re-calibrate white and black |
| Servo won't move | Check 5V power supply for servos |

## Serial Monitor Tips

Press Ctrl+C to stop monitoring. View in real-time:
```
Serial Monitor
Color Sensor initialized
Servos initialized
White calibration - R: 50 G: 45 B: 48
Black calibration - R: 1000 G: 980 B: 1050
Raw RGB - R: 200 G: 900 B: 950
Normalized - R%: 45.2 G%: 12.5 B%: 89.3
Detected color: BLUE
```

## Next Steps

1. **Customize Colors**: Edit color detection thresholds in `src/color_sensor.cpp`
2. **Adjust Servo Angles**: Modify angles in `src/servo_control.cpp`
3. **Tune Calibration**: Adjust in `data/app.js` if needed
4. **Add Logging**: Check `platformio.ini` for debug options

## PlatformIO Commands Reference

```bash
pio run              # Build firmware
pio run -t upload    # Upload firmware to ESP32
pio run -t uploadfs  # Upload SPIFFS files
pio device monitor   # Open serial monitor
pio run -t clean     # Clean build files
```

## Need Help?

Check `PROJECT_README.md` for detailed documentation and troubleshooting.
