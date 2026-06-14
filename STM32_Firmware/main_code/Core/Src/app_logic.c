#include "app_logic.h"
#include <stdio.h>
#include <stdlib.h>
#include "iks01a2.h"
#include "l6470.h"
#include "bsp_ui.h"
#include "bsp_analog.h"
#include "ds18b20.h"
#include "esp32_i2c.h"

// Tryby wyświetlania danych na ekranie
typedef enum {
    SHOW_POT = 0,
    SHOW_THERMISTOR,
    SHOW_DS18B20,
    SHOW_ENCODER,
    SHOW_PITCH
} DisplayMode_t;

// --- Timers for Logic ---
static uint32_t timer_logic = 0;
static uint32_t timer_imu = 0;
static uint32_t timer_print = 0;
static uint32_t timer_ds18 = 0;

// --- Communication Objects ---
extern ESP_Telemetry_t esp_telem;
extern ESP_Command_t   esp_cmd;
extern volatile uint8_t flag_esp_update;

// Wskaźnik na tablicę ADC
static volatile uint16_t* app_adc_values;

static DisplayMode_t current_mode = SHOW_POT;
static uint8_t motor_enabled = 0;
static float temp_ds18 = 0.0f;
volatile char global_key = 0;

static char last_key_state = 0;
static uint8_t mode_follow_pot = 0;
static uint16_t last_pot_raw = 0;

extern void App_CollectData(void);
extern void App_HandleCommands(void);

void App_Logic_Init(volatile uint16_t* p_adc_values) {
    app_adc_values = p_adc_values;
}

void App_Logic_Loop(void) {
    uint32_t now = HAL_GetTick();

    // LOGIKA I INTERFEJS
    if (now - timer_logic >= 20) {
        timer_logic = now;

        // Obsługa Klawiatury
        global_key = BSP_Keypad_Read();
        if (global_key != 0 && last_key_state == 0) {
            BSP_Buzzer_Beep(40); // Potwierdzenie dźwiękowe
            printf("Key: %c\r\n", global_key);

            // Proste Menu
            switch(global_key) {
                case '1': current_mode = SHOW_POT; break;
                case '2': current_mode = SHOW_THERMISTOR; break;
                case '3': current_mode = SHOW_DS18B20; break;
                case '4': current_mode = SHOW_ENCODER; break;
                case '5': current_mode = SHOW_PITCH; break;
                case '*': // Toggle Silnika
                    mode_follow_pot = !mode_follow_pot;

                    if(mode_follow_pot) {
                        printf("MODE: Potentiometer tracking ENABLED\r\n");
                        motor_enabled = 1; // Logiczne włączenie

                        // Zerujemy pozycję, żeby silnik nie "odkręcał" historii
                        L6470_SetHome();
                    } else {
                        printf("MODE: Potentiometer tracking DISABLED\r\n");
                        L6470_SoftStop();
                        motor_enabled = 0;
                    }
                    break;
            }
        }

        last_key_state = global_key;
        // Obsługa Wyświetlacza
        float val_to_show = 0;
        switch(current_mode) {
            case SHOW_POT:        val_to_show = (float)app_adc_values[0]; break;
            case SHOW_THERMISTOR: val_to_show = BSP_Get_Thermistor_TempC(); break;
            case SHOW_DS18B20:    val_to_show = temp_ds18; break;
            case SHOW_ENCODER:    val_to_show = (float)BSP_Encoder_GetCount(); break;
            case SHOW_PITCH:      val_to_show = iks.angle_pitch; break;
        }
        // Rzutowanie na int dla wyświetlacza 7-seg
        BSP_Display_SetVal((int16_t)val_to_show);

        if (mode_follow_pot) {
            uint16_t current_adc = app_adc_values[0]; // Odczyt z DMA (0-4095)

            // Reaguj tylko jeśli zmiana jest większa niż 100 jednostek ADC
            // To eliminuje drgania silnika od szumu
            if (abs((int)current_adc - (int)last_pot_raw) > 100) {

                // Mapowanie ADC (0-4095) na Stopnie (0.0 - 360.0)
                // 4095 to max wartość ADC 12-bit
                float target_deg = ((float)current_adc / 4095.0f) * 360.0f;

                // Wyślij do silnika
                L6470_GoToDeg(target_deg);

                // Zapisz ostatnią pozycję
                last_pot_raw = current_adc;
            }
        }
    }

    // Obsługa czujnika w interwale 1000 ms
    if (now - timer_ds18 >= 1000) {
        timer_ds18 = now;

        // Odczytaj wynik zlecony w poprzednim cyklu
        float t = DS18B20_ReadTemp();

        // Walidacja zakresu pomiarowego -55 do +125 i eliminacja wartości domyślnej 85
        if (t > -50.0f && t < 125.0f && t != 85.0f) {
            temp_ds18 = t;
        }

        // Zleć nową konwersję na następny cykl
        DS18B20_StartConversion();
    }

    // ODCZYT WOLNYCH SENSORÓW
    if (now - timer_imu >= 100) {
        timer_imu = now;
        // Aktualizacja IMU
        IKS_Update_All();
    }

    if (flag_esp_update == 1) {
        flag_esp_update = 0; // Clear flag

        App_CollectData();              // 1. Pack data
        ESP_SendTelemetry(&esp_telem);  // 2. Send via I2C

        if (ESP_ReadCommand(&esp_cmd)) {// 3. Check for commands
             App_HandleCommands();      // 4. Execute
        }
    }

    // DEBUG UART
    if (now - timer_print >= 2000) {
        timer_print = now;
        printf("MODE: %d | Pot: %.1f%% | TempPCB: %.1fC | DS18: %.1fC | Enc: %ld | Motor: %s\r\n",
               current_mode,
               BSP_Get_Potentiometer_Percent(),
               BSP_Get_Thermistor_TempC(),
               temp_ds18,
               BSP_Encoder_GetCount(),
               motor_enabled ? "ON" : "OFF");
    }
}
