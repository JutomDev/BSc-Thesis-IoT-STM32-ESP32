#include "l6470.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// --- Constants for Degree Calculation ---
#define MOTOR_STEPS_PER_REV  200.0f  // Standard stepper (1.8 deg)
#define L6470_MICROSTEPS     128.0f  // Driver microstepping setting
#define STEPS_PER_REV_TOTAL  (MOTOR_STEPS_PER_REV * L6470_MICROSTEPS) // 25600
#define MICROSTEPS_PER_DEG   (STEPS_PER_REV_TOTAL / 360.0f)           // ~71.111

static SPI_HandleTypeDef *L6470_SPI;

/* Funkcja Transfer: Daisy Chain celujacy w ST1 */
uint8_t L6470_Transfer(uint8_t byte_for_st1) {
    uint8_t tx_buff[2];
    uint8_t rx_buff[2];

    tx_buff[0] = 0x00;          // NOP dla ST2
    tx_buff[1] = byte_for_st1;  // Komenda dla ST1

    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(L6470_SPI, tx_buff, rx_buff, 2, 10);
    HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET);

    return rx_buff[1]; // Odpowiedz od ST1
}

// --- Parameter Setting ---
// --- Parameter Setting ---
void L6470_SetParam(uint8_t param, uint32_t value) {
    L6470_Transfer(L6470_CMD_SET_PARAM | param);

    // Sprawdzamy, ile bajtów ma dany rejestr
    uint8_t n_bytes = 1;
    switch(param) {
        // Rejestry 22-bitowe i 20-bitowe (3 bajty)
        case L6470_PARAM_ABS_POS:
        case L6470_PARAM_MARK:
        case L6470_PARAM_SPEED:
            n_bytes = 3;
            break;

        // Rejestry 16, 12, 10-bitowe (2 bajty)
        case L6470_PARAM_EL_POS:
        case L6470_PARAM_ACC:
        case L6470_PARAM_DEC:
        case L6470_PARAM_MAX_SPEED:
        case L6470_PARAM_MIN_SPEED:
        case L6470_PARAM_FS_SPD:
        case L6470_PARAM_INT_SPD:
        case L6470_PARAM_CONFIG:
        case L6470_PARAM_STATUS:
            n_bytes = 2;
            break;

        // Domyślnie 1 bajt (KVAL, K_THERM, etc.)
        default:
            n_bytes = 1;
            break;
    }

    // Wysyłamy bajty od najstarszego (MSB) do najmłodszego (LSB)
    if (n_bytes == 3) {
        L6470_Transfer((uint8_t)((value >> 16) & 0xFF));
    }
    if (n_bytes >= 2) {
        L6470_Transfer((uint8_t)((value >> 8) & 0xFF));
    }
    // Ostatni bajt (LSB) zawsze wysyłamy
    L6470_Transfer((uint8_t)(value & 0xFF));
}

// --- Init ---
void L6470_Init(SPI_HandleTypeDef *hspi) {
    L6470_SPI = hspi;
    printf("--- L6470 Init ---\r\n");

    // Hard Reset
    HAL_GPIO_WritePin(RST_PORT, RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(RST_PORT, RST_PIN, GPIO_PIN_SET);
    HAL_Delay(50);

    // Soft Reset & Config
    L6470_Transfer(L6470_CMD_RESET_DEVICE);
    HAL_Delay(10);

    // Power setup (KVAL)
    L6470_SetParam(L6470_PARAM_KVAL_HOLD, 0x25); // Holding KVAL (Low to prevent heating)
    L6470_SetParam(L6470_PARAM_KVAL_RUN,  0x90); // Run KVAL (Increased for torque)
    L6470_SetParam(L6470_PARAM_KVAL_ACC,  0x90); // Acceleration KVAL
    L6470_SetParam(L6470_PARAM_KVAL_DEC,  0x90); // Deceleration KVAL

    // Motion Parameters
    L6470_SetParam(L6470_PARAM_ACC, 0x040);       // High acceleration
    L6470_SetParam(L6470_PARAM_DEC, 0x040);       // High deceleration
    L6470_SetParam(L6470_PARAM_MAX_SPEED, 0x15);  // Max speed

    // Clear Status
    L6470_GetStatus();
}

// --- Speed Mode ---
void L6470_Run(uint8_t dir, uint32_t speed) {
    if (speed > 0xFFFFF) speed = 0xFFFFF;
    L6470_Transfer(L6470_CMD_RUN | (dir & 0x01));
    L6470_Transfer((uint8_t)((speed >> 16) & 0xFF));
    L6470_Transfer((uint8_t)((speed >> 8) & 0xFF));
    L6470_Transfer((uint8_t)(speed & 0xFF));
}

// --- Positioning Mode (Raw Steps) ---
void L6470_Move(uint8_t dir, uint32_t steps) {
    if (steps > 0x3FFFFF) steps = 0x3FFFFF; // 22-bit limit

    L6470_Transfer(L6470_CMD_MOVE | (dir & 0x01));
    L6470_Transfer((uint8_t)((steps >> 16) & 0xFF));
    L6470_Transfer((uint8_t)((steps >> 8) & 0xFF));
    L6470_Transfer((uint8_t)(steps & 0xFF));
}

void L6470_GoTo(int32_t abs_pos) {
    L6470_Transfer(L6470_CMD_GO_TO);
    L6470_Transfer((uint8_t)((abs_pos >> 16) & 0xFF));
    L6470_Transfer((uint8_t)((abs_pos >> 8) & 0xFF));
    L6470_Transfer((uint8_t)(abs_pos & 0xFF));
}

void L6470_SetHome(void) {
    L6470_Transfer(L6470_CMD_RESET_POS);
}

// --- Degree High-Level Functions ---

/**
 * @brief Move motor by specified degrees (relative)
 * @param deg Angle in degrees (e.g. 45.50, -90.0)
 */
void L6470_MoveDeg(float deg) {
    // Convert degrees to microsteps
	int32_t steps = (int32_t)(deg * MICROSTEPS_PER_DEG + 0.5f);

    // Determine direction based on sign
    uint8_t dir = (steps >= 0) ? DIR_FWD : DIR_REV;

    // Execute move (abs returns positive integer)
    L6470_Move(dir, (uint32_t)abs(steps));
}

/**
 * @brief Go to absolute angle position (0-360 scale is linear here)
 * @param deg Target angle in degrees
 */
void L6470_GoToDeg(float deg) {
    // Convert degrees to absolute microsteps
	int32_t target_pos = (int32_t)(deg * MICROSTEPS_PER_DEG + 0.5f);
    L6470_GoTo(target_pos);
}

// --- Feedback Functions ---

/**
 * @brief Get current position in raw steps (Standard)
 */
int32_t L6470_GetPosition(void) {
    // Send command
    L6470_Transfer(L6470_CMD_GET_PARAM | L6470_PARAM_ABS_POS);

    // Read 3 bytes (MSB first)
    uint8_t b2 = L6470_Transfer(L6470_CMD_NOP);
    uint8_t b1 = L6470_Transfer(L6470_CMD_NOP);
    uint8_t b0 = L6470_Transfer(L6470_CMD_NOP);

    // Combine
    int32_t val = (b2 << 16) | (b1 << 8) | b0;

    // Handle 22-bit sign extension
    if (val & 0x00200000) {
        val |= 0xFFC00000;
    }

    return val;
}

/**
 * @brief Get current position in Degrees (0.00 - 359.99)
 * @return Float representing angle within one revolution
 */
float L6470_GetPositionDeg(void) {
    int32_t raw_microsteps = L6470_GetPosition();

    float deg = (float)raw_microsteps / MICROSTEPS_PER_DEG;
    deg = fmodf(deg, 360.0f);

    if (deg < 0) deg += 360.0f;

    // Cosmetic fix: If 359.95+, show 0.00
    if (deg >= 359.95f) deg = 0.0f;

    return deg;
}

// --- System ---
void L6470_SoftStop(void) {
    L6470_Transfer(L6470_CMD_SOFT_STOP);
}

void L6470_HardHiZ(void) {
    L6470_Transfer(L6470_CMD_HARD_HIZ);
}

uint16_t L6470_GetStatus(void) {
    L6470_Transfer(L6470_CMD_GET_STATUS);
    uint8_t msb = L6470_Transfer(L6470_CMD_NOP);
    uint8_t lsb = L6470_Transfer(L6470_CMD_NOP);
    return (msb << 8) | lsb;
}

uint8_t L6470_CheckBusy(void) {
    uint16_t status = L6470_GetStatus();
    // Bit 1 (wartość 2) to flaga BUSY.
    // Jest aktywna stanem NISKIM (0).
//    // Jeśli (status & 0x0002) == 0, to silnik pracuje.
//    if ((status & 0x0002) == 0) {
//        return 1; // Silnik zajęty (JEDZIE)
//    } else {
//        return 0; // Silnik wolny (STOI)
//    }
    if (HAL_GPIO_ReadPin(BUSY_IHM_GPIO_Port, BUSY_IHM_Pin) == GPIO_PIN_RESET) {
            return 1; // Silnik JEDZIE
        } else {
            return 0; // Silnik STOI
        }
//}
//static uint8_t L6470_GetParam8(uint8_t param_addr) {
//    L6470_Transfer(L6470_CMD_GET_PARAM | param_addr);
//    return L6470_Transfer(L6470_CMD_NOP);
//}

//float L6470_GetSupplyVoltage(void) {
//    uint8_t adc_raw = L6470_GetParam8(L6470_PARAM_ADC_OUT);
//
//    if (adc_raw > 31) {
//        return 0.0f; // Comm Error
//    }
//
//    // Calculate voltage: (ADC + 1) * 0.0297 * Divider_Ratio
//    float pin_voltage = (float)(adc_raw + 1) * 0.0297f;
//
//    // Calibrated divider ratio for X-NUCLEO-IHM02A1
//    float real_voltage = pin_voltage * 14.7f;
//
//    return real_voltage;
//}
