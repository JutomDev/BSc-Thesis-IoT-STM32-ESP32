#pragma once
#include <Arduino.h>
#include <FreeRTOS.h>

// --- Data Structures (Must match STM32 esp32_i2c.h exactly) ---

// Telemetry from STM32
typedef struct __attribute__((packed)) {
    uint32_t uptime_ms;
    float    pot_percent;
    uint16_t light_raw;
    float    temp_pcb;
    float    temp_ds18;

    // IMU Data
    float    pitch;
    float    roll;
    float    yaw;

    // Motor & UI State
    int32_t  enc_count;
    uint16_t motor_status_reg;
    float    motor_voltage;
    uint8_t  motor_is_running;
    char     current_key;
    uint32_t error_flags;
    int32_t  motor_pos_abs;
} Telemetry_Data_t;

// Command IDs
enum CommandID {
    CMD_NONE = 0,
    CMD_MOTOR_RUN = 1,
    CMD_MOTOR_STOP = 2,
    CMD_BUZZER_BEEP = 3,    // BEEP = 3
    CMD_MOTOR_MOVE = 4,     // RUCH = 4
    CMD_MOTOR_GOTO = 5,     // IDŹ = 5
    CMD_MOTOR_HOME = 6,     // HOME = 6
    CMD_CLEAR_ERRORS = 7    // CLEAR = 7
};

// Command to STM32
typedef struct __attribute__((packed)) {
    uint8_t cmd_id;
    int32_t value;
} Command_Data_t;


// --- Data Manager Class (Thread-Safe) ---
class DataManager {
private:
    SemaphoreHandle_t mutex;
    Telemetry_Data_t incomingData; // Data from STM32
    Command_Data_t   nextCommand;  // Command waiting to be sent

public:
    DataManager() {
        mutex = xSemaphoreCreateMutex();
        memset(&incomingData, 0, sizeof(Telemetry_Data_t));
        // Init with CMD_NONE
        nextCommand.cmd_id = CMD_NONE;
        nextCommand.value = 0;
    }

    // --- I2C Methods ---

   // Update telemetry from I2C ISR
    void updateTelemetry(const Telemetry_Data_t& data) {
        if (xSemaphoreTake(mutex, pdMS_TO_TICKS(5))) { 
            incomingData = data;
            xSemaphoreGive(mutex); 
        }
    }

    // Get pending command for I2C ISR
    Command_Data_t getAndClearCommand() {
        Command_Data_t cmdToSend;
        // Default safe response
        cmdToSend.cmd_id = CMD_NONE;
        cmdToSend.value = 0;

        if (xSemaphoreTake(mutex, pdMS_TO_TICKS(5))) {
            // Copy queued command
            cmdToSend = nextCommand;
            // Clear queue after reading
            nextCommand.cmd_id = CMD_NONE; 
            nextCommand.value = 0;
            xSemaphoreGive(mutex);
        }
        return cmdToSend;
    }

    // --- Web/App Methods ---

    // Get telemetry for Web Server
    Telemetry_Data_t getTelemetry() {
        Telemetry_Data_t temp;
        // Return zeros if mutex fails
        memset(&temp, 0, sizeof(Telemetry_Data_t));
        
        if (xSemaphoreTake(mutex, pdMS_TO_TICKS(10))) {
            temp = incomingData;
            xSemaphoreGive(mutex);
        }
        return temp;
    }

    // Queue command from Web Server
    void sendCommand(uint8_t id, int32_t val) {
        if (xSemaphoreTake(mutex, pdMS_TO_TICKS(10))) {
            nextCommand.cmd_id = id;
            nextCommand.value = val;
            xSemaphoreGive(mutex);
        }
    }
};

extern DataManager globalData;