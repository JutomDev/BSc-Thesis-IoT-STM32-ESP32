#ifndef BSP_UI_H_
#define BSP_UI_H_

#include "main.h"

// --- Public Structs ---
typedef struct {
    uint8_t digit_1;
    uint8_t digit_2;
    uint8_t digit_3;
    uint8_t digit_4;
} Display_Data_t;

// --- Public Functions ---

// Initialization
void BSP_UI_Init(void);

// Display Control
void BSP_Display_SetVal(uint16_t value); // Set number 0-9999
void BSP_Display_Update_IT(void);        // Call this in Timer Interrupt (e.g. 1kHz)
void BSP_Display_SetRaw(uint8_t mask);

// Keypad
char BSP_Keypad_Read(void);              // Returns '0'-'9', '*', '#', or 0 if none

// Encoder
int32_t BSP_Encoder_GetCount(void);      // Returns current counter
void BSP_Encoder_Update_IT(void);        // Call in Timer Interrupt (polling)

// Buzzer
void BSP_Buzzer_Set(uint8_t state);      // 1 = ON, 0 = OFF
void BSP_Buzzer_Beep(uint32_t ms);       // Blocking beep (simple helper)

#endif /* BSP_UI_H_ */
