/*
 * esp32_i2c.c
 * Implementation of I2C driver for ESP32
 */

#include "esp32_i2c.h"
#include <string.h>
#include <stdio.h>

static I2C_HandleTypeDef *esp_i2c;

// Initialize local pointer to I2C handle
void ESP_Init(I2C_HandleTypeDef *hi2c) {
    esp_i2c = hi2c;
}

// Send Data to ESP32 (Master Write)
void ESP_SendTelemetry(ESP_Telemetry_t *data) {
    if(!esp_i2c) return;

    // Blocking transmit (safe in main loop)
    HAL_I2C_Master_Transmit(
        esp_i2c,
        ESP32_I2C_ADDR_HAL,
        (uint8_t*)data,
        sizeof(ESP_Telemetry_t),
        50
    );
}

// Read Command from ESP32 (Master Read)
// Returns 1 if new command received, 0 otherwise
uint8_t ESP_ReadCommand(ESP_Command_t *cmd_out) {
    if(!esp_i2c) return 0;

    ESP_Command_t temp_cmd;

    // Read the command struct
    HAL_StatusTypeDef status = HAL_I2C_Master_Receive(
        esp_i2c,
        ESP32_I2C_ADDR_HAL,
        (uint8_t*)&temp_cmd,
        sizeof(ESP_Command_t),
        50
    );

    if (status == HAL_OK) {
        if (temp_cmd.cmd_id != CMD_NONE) {
            *cmd_out = temp_cmd;
            return 1; // Valid command received
        }
    }
    return 0;
}
