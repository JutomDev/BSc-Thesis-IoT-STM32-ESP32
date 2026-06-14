#include <Arduino.h>
#include "shared_data.h"
#include "modules/camera_driver.h"
#include "modules/i2c_slave.h"
#include "modules/web_server.h"
#include "modules/stream_server.h"

// Global data object definition
DataManager globalData;

void setup() {
    Serial.begin(115200);

    // 2. Initialize I2C Slave
    // Address e.g. 0x42, SDA/SCL pins defined in config
    initI2CSlave(); 

    // 3. Initialize Camera
    if(!initCamera()) {
        Serial.println("Camera initialization failed!");
        while(1);
    }

    // 4. Initialize WiFi and Web Server
    // Starts an asynchronous server on port 80
    initWebServer(); 
    
    initStreamServer();
    
    Serial.println("System ready. Waiting for STM32 and Web Client.");
}

void loop() {
    
    delay(1000);

    // Test: Send command every 10 seconds
    static unsigned long lastCmd = 0;
    if (millis() - lastCmd > 10000) {
        lastCmd = millis();
        Serial.println("Queuing BEEP command...");
        globalData.sendCommand(3, 50); 
    }

    delay(500);
}