/*
 * esp32_i2c.h
 * Protocol definition for STM32 <-> ESP32 communication
 */

#ifndef INC_ESP32_I2C_H_
#define INC_ESP32_I2C_H_

#include "main.h"

// I2C Address (Left-shifted for HAL: 0x42 << 1 = 0x84)
#define ESP32_I2C_ADDR_HAL   (0x42 << 1)

// Force 1-byte alignment to match ESP32 structure exactly
#pragma pack(push, 1)

// --- Telemetry Structure (STM32 -> ESP32) ---
typedef struct {
    uint32_t uptime_ms;        // System uptime
    float    pot_percent;      // Potentiometer 0-100%
    uint16_t light_raw;        // Phototransistor ADC
    float    temp_pcb;         // Thermistor Temp
    float    temp_ds18;        // DS18B20 Temp

    // IMU Data
    float    pitch;            // Angle X (Tilt Forward/Back)
	float    roll;             // Angle Y (Tilt Left/Right)
	float    yaw;              // Angle Z (Compass/Rotation)

    // Motor & UI State
    int32_t  enc_count;        // Encoder value
    uint16_t motor_status_reg; // L6470 Status Register
    float    motor_voltage;
    uint8_t  motor_is_running; // 1 = Moving, 0 = Stopped
    char     current_key;      // Currently pressed key (0 if none)
    uint32_t error_flags;      // Error bitmask
    int32_t  motor_pos_abs;
} ESP_Telemetry_t;

// --- Command Structure (ESP32 -> STM32) ---
typedef struct {
    uint8_t cmd_id;            // Command Enum
    int32_t value;             // Parameter (speed, time, etc.)
} ESP_Command_t;

#pragma pack(pop)

// --- Command IDs ---
typedef enum {
    CMD_NONE = 0,
    CMD_MOTOR_RUN = 1,
    CMD_MOTOR_STOP = 2,
    CMD_BUZZER_BEEP = 3,    // BEEP = 3
    CMD_MOTOR_MOVE = 4,     // RUCH = 4
    CMD_MOTOR_GOTO = 5,     // IDŹ = 5
    CMD_MOTOR_HOME = 6,     // HOME = 6
    CMD_CLEAR_ERRORS = 7    // CLEAR = 7
} ESP_CmdID_t;

// --- Error Flags ---
#define ERR_DS18B20_DISCONNECTED  (1 << 0)
#define ERR_IMU_FAILURE           (1 << 1)
#define ERR_MOTOR_DRIVER          (1 << 2)

// --- Function Prototypes ---
void ESP_Init(I2C_HandleTypeDef *hi2c);
void ESP_SendTelemetry(ESP_Telemetry_t *data);
uint8_t ESP_ReadCommand(ESP_Command_t *cmd_out);

#endif /* INC_ESP32_I2C_H_ */
