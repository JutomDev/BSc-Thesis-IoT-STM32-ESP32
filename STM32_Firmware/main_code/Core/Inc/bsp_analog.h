#ifndef BSP_ANALOG_H_
#define BSP_ANALOG_H_

#include "main.h"

// --- Public Functions ---

// Raw ADC buffer pointer (set this in Init)
void BSP_Analog_Init(volatile uint16_t* dma_buffer);

// Get Physical Values
float BSP_Get_Potentiometer_Percent(void); // 0.0 - 100.0 %
float BSP_Get_Thermistor_TempC(void);      // Temperature in Celsius
uint16_t BSP_Get_Photo_Raw(void);          // Raw value (0-4095)

#endif /* BSP_ANALOG_H_ */
