#include "bsp_ui.h"
#include <stdio.h>

// --- Private Variables ---
static volatile uint16_t disp_number = 0;
static uint8_t disp_digit_idx = 0;
static volatile uint8_t raw_override_mask = 0;

// Segment map for Common Anode/Cathode (0-9)
// Adjust bits according to schematic (A,B,C,D,E,F,G,DP)
static const uint8_t SEG_MAP[] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

// Encoder state
static volatile int32_t enc_count = 0;

// --- Private Helper Functions ---
static void Set_Segments(uint8_t mask) {
    // Writing to pins defined in main.h
    HAL_GPIO_WritePin(D3_A_GPIO_Port,  D3_A_Pin,  (mask & 0x01));
    HAL_GPIO_WritePin(D4_B_GPIO_Port,  D4_B_Pin,  (mask & 0x02));
    HAL_GPIO_WritePin(D5_C_GPIO_Port,  D5_C_Pin,  (mask & 0x04));
    HAL_GPIO_WritePin(D0_D_GPIO_Port,  D0_D_Pin,  (mask & 0x08));
    HAL_GPIO_WritePin(D1_E_GPIO_Port,  D1_E_Pin,  (mask & 0x10));
    HAL_GPIO_WritePin(D2_F_GPIO_Port,  D2_F_Pin,  (mask & 0x20));
    HAL_GPIO_WritePin(D7_G_GPIO_Port,  D7_G_Pin,  (mask & 0x40));
    HAL_GPIO_WritePin(D6_DP_GPIO_Port, D6_DP_Pin, (mask & 0x80));
}
//static void Set_Segments(uint8_t mask) {
//    HAL_GPIO_WritePin(D3_A_GPIO_Port,  D3_A_Pin,  (mask & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D4_B_GPIO_Port,  D4_B_Pin,  (mask & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D5_C_GPIO_Port,  D5_C_Pin,  (mask & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D0_D_GPIO_Port,  D0_D_Pin,  (mask & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D1_E_GPIO_Port,  D1_E_Pin,  (mask & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D2_F_GPIO_Port,  D2_F_Pin,  (mask & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D7_G_GPIO_Port,  D7_G_Pin,  (mask & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//    HAL_GPIO_WritePin(D6_DP_GPIO_Port, D6_DP_Pin, (mask & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);
//}

// --- Public Implementation ---

void BSP_UI_Init(void) {
    // Clear display
	HAL_GPIO_WritePin(DISPLAY_1_GPIO_Port, DISPLAY_1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DISPLAY_2_GPIO_Port, DISPLAY_2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DISPLAY_3_GPIO_Port, DISPLAY_3_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DISPLAY_4_GPIO_Port, DISPLAY_4_Pin, GPIO_PIN_RESET);
}

void BSP_Display_SetVal(uint16_t value) {
    if(value > 9999) value = 9999;
    disp_number = value;
}

void BSP_Display_SetRaw(uint8_t mask) {
    raw_override_mask = mask;
}

// CRITICAL: Call this function in TIM4_IRQHandler (approx every 2-4ms)
void BSP_Display_Update_IT(void) {

	HAL_GPIO_WritePin(DISPLAY_1_GPIO_Port, DISPLAY_1_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DISPLAY_2_GPIO_Port, DISPLAY_2_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DISPLAY_3_GPIO_Port, DISPLAY_3_Pin, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(DISPLAY_4_GPIO_Port, DISPLAY_4_Pin, GPIO_PIN_RESET);

    // 2. Extract digit value

    if (raw_override_mask != 0) {

		Set_Segments(raw_override_mask);
	} else {
		uint8_t val = 0;
		if(disp_digit_idx == 0) val = (disp_number / 1000) % 10;
		else if(disp_digit_idx == 1) val = (disp_number / 100) % 10;
		else if(disp_digit_idx == 2) val = (disp_number / 10) % 10;
		else if(disp_digit_idx == 3) val = disp_number % 10;

		Set_Segments(SEG_MAP[val]);
	}

    // 4. Turn on active digit
    switch(disp_digit_idx) {
		case 0: HAL_GPIO_WritePin(DISPLAY_1_GPIO_Port, DISPLAY_1_Pin, GPIO_PIN_SET); break;
		case 1: HAL_GPIO_WritePin(DISPLAY_2_GPIO_Port, DISPLAY_2_Pin, GPIO_PIN_SET); break;
		case 2: HAL_GPIO_WritePin(DISPLAY_3_GPIO_Port, DISPLAY_3_Pin, GPIO_PIN_SET); break;
		case 3: HAL_GPIO_WritePin(DISPLAY_4_GPIO_Port, DISPLAY_4_Pin, GPIO_PIN_SET); break;
	}
    // 5. Increment index
    disp_digit_idx++;
    if(disp_digit_idx > 3) disp_digit_idx = 0;
}

// Simple Matrix Scan (3 Columns x 4 Rows)
char BSP_Keypad_Read(void) {
    // Columns (Output): KEYB_VER1, VER2, VER3
    // Rows (Input): KEYB_HOR1, HOR2, HOR3, HOR4

    // Define ports/pins arrays for cleaner loop
    GPIO_TypeDef* col_ports[] = {KEYB_VER1_GPIO_Port, KEYB_VER2_GPIO_Port, KEYB_VER3_GPIO_Port};
    uint16_t col_pins[] = {KEYB_VER1_Pin, KEYB_VER2_Pin, KEYB_VER3_Pin};

    GPIO_TypeDef* row_ports[] = {KEYB_HOR1_GPIO_Port, KEYB_HOR2_GPIO_Port, KEYB_HOR3_GPIO_Port, KEYB_HOR4_GPIO_Port};
    uint16_t row_pins[] = {KEYB_HOR1_Pin, KEYB_HOR2_Pin, KEYB_HOR3_Pin, KEYB_HOR4_Pin};

    char key_map[4][3] = {
            {'7', '4', '1'}, // Wiersz 0 (Góra)
            {'8', '5', '2'}, // Wiersz 1
            {'9', '6', '3'}, // Wiersz 2
            {'*', '#', '0'}  // Wiersz 3 (Dół) - Zmieniłem * na A, jeśli to klawiatura 3x4 to może być *, 0, #
    };

    for(int c = 0; c < 3; c++) {
        // Activate column (Low)
        HAL_GPIO_WritePin(col_ports[c], col_pins[c], GPIO_PIN_RESET);

        // Check rows
        for(int r = 0; r < 4; r++) {
            if(HAL_GPIO_ReadPin(row_ports[r], row_pins[r]) == GPIO_PIN_RESET) {
                // Deactivate column before return
                HAL_GPIO_WritePin(col_ports[c], col_pins[c], GPIO_PIN_SET);
                return key_map[r][c];
            }
        }
        // Deactivate column (High)
        HAL_GPIO_WritePin(col_ports[c], col_pins[c], GPIO_PIN_SET);
    }
    return 0; // No key
}

static const int8_t encoder_table[16] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
static uint8_t enc_prev_state = 0;

void BSP_Encoder_Update_IT(void) {
	uint8_t a = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2);  // CLK
	uint8_t b = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_12); // DT

	uint8_t enc_curr_state = (a << 1) | b;

	uint8_t idx = (enc_prev_state << 2) | enc_curr_state;

	enc_count += encoder_table[idx & 0x0F];

	enc_prev_state = enc_curr_state;
}

int32_t BSP_Encoder_GetCount(void) {
    return enc_count/2;
}

void BSP_Buzzer_Set(uint8_t state) {
    extern TIM_HandleTypeDef htim3;
    if(state) __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 500); // 50% duty
    else __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
}

void BSP_Buzzer_Beep(uint32_t ms) {
    BSP_Buzzer_Set(1);
    HAL_Delay(ms);
    BSP_Buzzer_Set(0);
}
