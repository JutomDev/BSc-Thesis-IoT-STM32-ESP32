#include "modules/i2c_slave.h"
#include "config_pins.h"
#include "shared_data.h"
#include <Wire.h>

TwoWire SlaveWire(1);
// Triggered when STM32 writes data (Telemetry)
void onReceive(int len) {
    if (len == sizeof(Telemetry_Data_t)) {
        Telemetry_Data_t buffer;
        // Read bytes directly into struct
        Wire.readBytes((char*)&buffer, len);
        // Update global storage
        globalData.updateTelemetry(buffer);
    } else {
        // Flush buffer if size mismatch (error handling)
        while(Wire.available()) Wire.read();
    }
}

// Triggered when STM32 requests data (Command)
void onRequest() {
    // Get pending command (or CMD_NONE)
    Command_Data_t cmd = globalData.getAndClearCommand();
    
    // Write struct bytes to I2C bus
    Wire.write((uint8_t*)&cmd, sizeof(Command_Data_t));
}

// --- Init Function ---
void initI2CSlave() {
    // Setup pins for ESP32-S3
    Wire.setPins(EXT_I2C_SDA, EXT_I2C_SCL);
    
    // Start as Slave
    Wire.begin(EXT_I2C_ADDR);
    
    // Register callbacks
    Wire.onReceive(onReceive);
    Wire.onRequest(onRequest);
    
    Serial.printf("I2C Slave started at 0x%02X. Telemetry size: %d bytes\n", 
                  EXT_I2C_ADDR, sizeof(Telemetry_Data_t));
}