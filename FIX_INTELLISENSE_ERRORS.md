# Sửa Lỗi IntelliSense - Hướng Dẫn Chi Tiết

## Vấn Đề
VS Code C/C++ IntelliSense không tìm thấy các file header của PlatformIO libraries (`ArduinoJson.h`, `ESPAsyncWebServer.h`, v.v.). Đây là **lỗi IntelliSense**, không phải lỗi biên dịch thực sự.

## Giải Pháp

### 1. **Reload C/C++ Extension** (Cách nhanh nhất)
1. Nhấn `Ctrl + Shift + P` để mở Command Palette
2. Gõ: `C/C++: Reset IntelliSense Database`
3. Nhấn Enter

### 2. **Restart VS Code**
1. Đóng VS Code hoàn toàn
2. Mở lại project ColorSensorESP32

### 3. **Rebuild IntelliSense Database**
1. Nhấn `Ctrl + Shift + P`
2. Gõ: `Developer: Reload Window`
3. Nhấn Enter

### 4. **Xoá Folder .vscode và Rebuild** (Nếu cách trên không hoạt động)
1. Xoá folder `.vscode` trong project
2. Chạy: `pio run -t build` trong terminal
3. Mở lại VS Code

## Verification - Kiểm Tra Lỗi Biên Dịch

Các lỗi IntelliSense **KHÔNG ảnh hưởng** đến biên dịch. Để kiểm tra xem có lỗi thực sự không:

```bash
pio run
```

Nếu build thành công, project OK! Lỗi squiggles trong VS Code chỉ là IntelliSense.

## File Đã Cập Nhật

✅ **`.vscode/c_cpp_properties.json`**
- Thêm đường dẫn thư viện PlatformIO
- Thêm include paths cho ArduinoJson, AsyncTCP, ESP32Servo

✅ **`.vscode/settings.json`**
- Cấu hình PlatformIO as IntelliSense provider
- Thiết lập Python interpreter

✅ **`src/websocket_handler.cpp`**
- Sửa `notifyClients()` function
- Thêm reference đến global `ws` object
- Đảm bảo dữ liệu được gửi đến clients

## Các Bước Tiếp Theo

### Build & Upload
```bash
# Build firmware
pio run

# Upload to ESP32
pio run -t upload

# Upload web files (SPIFFS)
pio run -t uploadfs
```

### Monitor Serial
```bash
pio device monitor
```

### Web Interface
1. Tìm IP từ serial monitor: `WiFi connected! IP: 192.168.X.X`
2. Mở browser: `http://192.168.X.X`

## Troubleshooting - Nếu Vẫn Còn Lỗi

### Lỗi "configurationProvider not found"
```json
// Trong .vscode/settings.json
{
    "C_Cpp.default.configurationProvider": "platformio"
}
```

### Lỗi "Arduino.h not found"
- Đảm bảo PlatformIO extension đã cài đặt
- Chạy: `pio run` để download packages

### Lỗi Library Path
- Kiểm tra: `C:/Users/Admin/.platformio/packages/`
- Nếu folder không đầy đủ, chạy: `pio run --verbose`

## Ghi Chú Quan Trọng

⚠️ **Squiggles (gạch chân đỏ) ≠ Lỗi Biên Dịch**
- Nếu `pio run` thành công, project OK
- Squiggles chỉ là vấn đề IntelliSense VS Code

✅ **PlatformIO tự quản lý:**
- Include paths
- Library paths
- Compiler flags
- Version compatibility

## Command Reference

| Command | Mục đích |
|---------|---------|
| `pio run` | Build project |
| `pio run -t upload` | Upload firmware |
| `pio run -t uploadfs` | Upload SPIFFS files |
| `pio device monitor` | Serial monitor |
| `pio run --verbose` | Build with details |
| `pio lib list` | Liệt kê libraries |

---

**Nếu vẫn có vấn đề**, hãy thực hiện:
1. Xoá `.pio` folder
2. Xoá `.vscode` folder  
3. Chạy `pio run` (sẽ download packages lại)
4. Mở lại VS Code
