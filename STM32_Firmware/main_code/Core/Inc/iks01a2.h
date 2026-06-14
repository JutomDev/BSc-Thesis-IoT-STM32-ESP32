#ifndef INC_IKS01A2_H_
#define INC_IKS01A2_H_

#include "main.h"

#define ADDR_LSM6DSL    (0xD6)
#define ADDR_LPS22HB    (0xBA)
#define ADDR_HTS221     (0xBE)
#define ADDR_MAG        (0x3C)

typedef struct {
    // --- Surowe dane (RAW) ---
    int16_t acc_x_raw, acc_y_raw, acc_z_raw;
    int16_t gyro_x_raw, gyro_y_raw, gyro_z_raw;
    int16_t mag_x_raw, mag_y_raw, mag_z_raw;

    // --- Dane przeliczone (Fizyczne) ---
    float acc_x_g, acc_y_g, acc_z_g;       // Przyspieszenie w [g]
    float gyro_x_dps, gyro_y_dps, gyro_z_dps; // Prędkość kątowa [stopnie/s]
    float mag_x_gauss, mag_y_gauss, mag_z_gauss; // Pole magnetyczne [Gauss]

    // --- Dane środowiskowe ---
    float temp_c;      // Temperatura [C]
    float humid_rh;    // Wilgotność [%]
    float press_hpa;   // Ciśnienie [hPa]

    // --- Obliczone Kąty (Prosta Fuzja) ---
    float angle_pitch; // Pochylenie przód-tył
    float angle_roll;  // Przechylenie lewo-prawo
    float angle_yaw; // Obrót lewo-prawo

    uint8_t tap_detected;
} IKS_Data_t;

extern IKS_Data_t iks;

void IKS_Init(I2C_HandleTypeDef *hi2c);
void IKS_Update_All(void); // Jedna funkcja do wszystkiego

#endif
