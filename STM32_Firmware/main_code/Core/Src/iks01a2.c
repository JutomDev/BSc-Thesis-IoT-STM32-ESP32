#include "iks01a2.h"
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

static I2C_HandleTypeDef *IKS_I2C;
IKS_Data_t iks = {0};

// Kalibracja
static float t0_c, t1_c, h0_rh, h1_rh;
static int16_t t0_out, t1_out, h0_out, h1_out;

void IKS_Write(uint8_t addr, uint8_t reg, uint8_t val) {
    HAL_I2C_Mem_Write(IKS_I2C, addr, reg, 1, &val, 1, 100);
}

uint8_t IKS_Read(uint8_t addr, uint8_t reg) {
    uint8_t val = 0;
    HAL_I2C_Mem_Read(IKS_I2C, addr, reg, 1, &val, 1, 100);
    return val;
}

void HTS_Calib(void) {
    uint8_t cal[16];
    HAL_I2C_Mem_Read(IKS_I2C, ADDR_HTS221, 0x30 | 0x80, 1, cal, 16, 100);
    int16_t T0_degC_x8 = cal[2] | ((cal[5] & 0x03) << 8);
    int16_t T1_degC_x8 = cal[3] | ((cal[5] & 0x0C) << 6);
    t0_c = T0_degC_x8 / 8.0f; t1_c = T1_degC_x8 / 8.0f;
    t0_out = (int16_t)(cal[13] << 8) | cal[12];
    t1_out = (int16_t)(cal[15] << 8) | cal[14];
    h0_rh = cal[0] / 2.0f; h1_rh = cal[1] / 2.0f;
    h0_out = (int16_t)(cal[7] << 8) | cal[6];
    h1_out = (int16_t)(cal[11] << 8) | cal[10];
}

void IKS_Init(I2C_HandleTypeDef *hi2c) {
    IKS_I2C = hi2c;

    // 1. LSM6DSL (Akcelerometr + Żyroskop)
    // CTRL1_XL (0x10) -> Akcelerometr: 0x60 = 416Hz, 2g range
    IKS_Write(ADDR_LSM6DSL, 0x10, 0x60);

    // --- TUTAJ BYŁ BŁĄD: BRAKOWAŁO TEJ LINII ---
    // CTRL2_G (0x11)  -> Żyroskop: 0x60 = 416Hz, 2000 dps range
    IKS_Write(ADDR_LSM6DSL, 0x11, 0x60);

    // TAP setup
    IKS_Write(ADDR_LSM6DSL, 0x58, 0x90);
    IKS_Write(ADDR_LSM6DSL, 0x5E, 0x02); // Enable TAP interrupt

    // 2. LPS22HB (Ciśnienie) - 0x10 = 10Hz, Continuous
    IKS_Write(ADDR_LPS22HB, 0x10, 0x20); // Zmieniłem na 0x20 (10Hz) - stabilniej

    // 3. HTS221 (Wilgotność/Temp) - Power UP, 1Hz
    IKS_Write(ADDR_HTS221, 0x20, 0x81); // Power UP + 1Hz

    // 4. LSM303AGR (Magnetometr) - Continuous mode
    IKS_Write(ADDR_MAG, 0x60, 0x00); // CFG_REG_A_M (10Hz, Continuous)
    IKS_Write(ADDR_MAG, 0x62, 0x01); // CFG_REG_C_M (Continuous measurement)

    // Pobierz kalibrację dla HTS221 (Temp/Hum)
    HTS_Calib();
}

// Funkcja sprawdzajaca wszystko "na piechote"
void IKS_Update_All(void) {
    uint8_t buff[6];

    uint8_t new_acc = 0;
//    uint8_t new_mag = 0;
    // --- 1. AKCELEROMETR i ŻYROSKOP (LSM6DSL) ---
    // Sprawdzamy status: Bit 0 (XL - Acc) i Bit 1 (G - Gyro) w rejestrze STATUS (0x1E)
    uint8_t status_lsm6 = IKS_Read(ADDR_LSM6DSL, 0x1E);

    uint8_t tap_src = IKS_Read(ADDR_LSM6DSL, 0x1C);
    // A) Akcelerometr
    if (status_lsm6 & 0x01) {
        HAL_I2C_Mem_Read(IKS_I2C, ADDR_LSM6DSL, 0x28, 1, buff, 6, 100);

        iks.acc_x_raw = (int16_t)(buff[1] << 8 | buff[0]);
        iks.acc_y_raw = (int16_t)(buff[3] << 8 | buff[2]);
        iks.acc_z_raw = (int16_t)(buff[5] << 8 | buff[4]);

        // Przeliczanie na [g]. Czułość 0.061 mg/LSB dla zakresu +/- 2g
        float sens_acc = 0.061f / 1000.0f;
        iks.acc_x_g = iks.acc_x_raw * sens_acc;
        iks.acc_y_g = iks.acc_y_raw * sens_acc;
        iks.acc_z_g = iks.acc_z_raw * sens_acc;

        new_acc = 1;
    }

    // B) Żyroskop
    if (status_lsm6 & 0x02) {
        HAL_I2C_Mem_Read(IKS_I2C, ADDR_LSM6DSL, 0x22, 1, buff, 6, 100);

        iks.gyro_x_raw = (int16_t)(buff[1] << 8 | buff[0]);
        iks.gyro_y_raw = (int16_t)(buff[3] << 8 | buff[2]);
        iks.gyro_z_raw = (int16_t)(buff[5] << 8 | buff[4]);

        // Przeliczanie na [dps]. Czułość 70 mdps/LSB dla zakresu 2000 dps
        float sens_gyro = 70.0f / 1000.0f;
        iks.gyro_x_dps = iks.gyro_x_raw * sens_gyro;
        iks.gyro_y_dps = iks.gyro_y_raw * sens_gyro;
        iks.gyro_z_dps = iks.gyro_z_raw * sens_gyro;
    }

    // --- C. WYKRYWANIE STUKNIĘCIA (TAP) ---
	// Sprawdzamy rejestr TAP_SRC (0x1C).
	// Bit 5 (SINGLE_TAP) mówi nam, czy wykryto pojedyncze stuknięcie.
	// Uwaga: Odczyt tego rejestru zazwyczaj "czyści" flagę w czujniku.
	if (tap_src & 0x20) { // 0x20 to bit 5
		iks.tap_detected = 1; // Ustawiamy flagę dla głównej pętli
	}
    // --- 2. MAGNETOMETR (LSM303AGR) ---
    // Sprawdzamy STATUS_REG_M (0x67), bit 3 (ZYXDA - nowe dane dostępne)
    if (IKS_Read(ADDR_MAG, 0x67) & 0x08) {
        // Czytamy 6 bajtów od rejestru 0x68 (z autoincrement 0x80)
        HAL_I2C_Mem_Read(IKS_I2C, ADDR_MAG, 0x68 | 0x80, 1, buff, 6, 100);

        iks.mag_x_raw = (int16_t)(buff[1] << 8 | buff[0]);
        iks.mag_y_raw = (int16_t)(buff[3] << 8 | buff[2]);
        iks.mag_z_raw = (int16_t)(buff[5] << 8 | buff[4]);

        // Przeliczanie na [Gauss]. Czułość 1.5 mG/LSB
        float sens_mag = 1.5f / 1000.0f;
        iks.mag_x_gauss = iks.mag_x_raw * sens_mag;
        iks.mag_y_gauss = iks.mag_y_raw * sens_mag;
        iks.mag_z_gauss = iks.mag_z_raw * sens_mag;
    }

    // --- 3. CIŚNIENIE (LPS22HB) ---
    // Status (0x27), bit 0 (P_DA)
    if (IKS_Read(ADDR_LPS22HB, 0x27) & 0x01) {
        uint8_t raw[3];
        HAL_I2C_Mem_Read(IKS_I2C, ADDR_LPS22HB, 0x28 | 0x80, 1, raw, 3, 100);
        uint32_t val = (raw[2] << 16) | (raw[1] << 8) | raw[0];
        iks.press_hpa = val / 4096.0f;
    }

    // --- 4. WILGOTNOŚĆ i TEMP (HTS221) ---
    // Status (0x27), bit 0 (T_DA) i bit 1 (H_DA)
    uint8_t status_hts = IKS_Read(ADDR_HTS221, 0x27);
    if ((status_hts & 0x03) == 0x03) { // Jeśli mamy i temp i wilgotność
        // Odczyt wilgotności
        int16_t h_out;
        HAL_I2C_Mem_Read(IKS_I2C, ADDR_HTS221, 0x28 | 0x80, 1, buff, 2, 100);
        h_out = (int16_t)(buff[1] << 8 | buff[0]);
        // Wzór interpolacji (z Twojego kodu)
        iks.humid_rh = ((float)(h_out - h0_out) * (h1_rh - h0_rh) / (h1_out - h0_out)) + h0_rh;

        // Odczyt temperatury
        int16_t t_out;
        HAL_I2C_Mem_Read(IKS_I2C, ADDR_HTS221, 0x2A | 0x80, 1, buff, 2, 100);
        t_out = (int16_t)(buff[1] << 8 | buff[0]);
        // Wzór interpolacji (z Twojego kodu)
        iks.temp_c = ((float)(t_out - t0_out) * (t1_c - t0_c) / (t1_out - t0_out)) + t0_c;
    }

    // --- 5. MATEMATYKA (Fuzja Danych) ---
    if (new_acc) {
		// A. Pitch i Roll (Inklinometr)
		iks.angle_pitch = atan2f(iks.acc_y_g, sqrtf(iks.acc_x_g * iks.acc_x_g + iks.acc_z_g * iks.acc_z_g)); // w radianach na chwile
		iks.angle_roll  = atan2f(-iks.acc_x_g, iks.acc_z_g); // w radianach na chwile

		// Zapamietujemy radiany do obliczen Yawa
		float pitch_rad = iks.angle_pitch;
		float roll_rad  = iks.angle_roll;

		// Konwersja na stopnie dla wyswietlania
		iks.angle_pitch *= 180.0f / M_PI;
		iks.angle_roll  *= 180.0f / M_PI;

		// B. Yaw (Kompas z kompensacją przechyłu)
		if (1) { // Mozesz tu dac 'if (new_mag)', ale lepiej liczyc zawsze na ostatnich danych

			float Bx = iks.mag_x_gauss;
			float By = iks.mag_y_gauss;
			float Bz = iks.mag_z_gauss;

			// Wzory na rotację wektora magnetycznego (odkręcenie Pitch i Roll)
			float Xh = Bx * cosf(pitch_rad) + Bz * sinf(pitch_rad);
			float Yh = Bx * sinf(roll_rad) * sinf(pitch_rad) + By * cosf(roll_rad) - Bz * sinf(roll_rad) * cosf(pitch_rad);

			// Obliczenie Yaw
			iks.angle_yaw = atan2f(Yh, Xh) * 180.0f / M_PI;

			// Korekta: atan2 zwraca -180 do +180. Zamieniamy na 0-360 (jak w kompasie)
			if (iks.angle_yaw < 0) {
				iks.angle_yaw += 360.0f;
			}
		}
	}
}
