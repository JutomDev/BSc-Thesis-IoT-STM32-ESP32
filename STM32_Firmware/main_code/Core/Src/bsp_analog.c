#include "bsp_analog.h"
#include <math.h>

static volatile uint16_t* adc_buf = NULL;

void BSP_Analog_Init(volatile uint16_t* dma_buffer) {
    adc_buf = dma_buffer;
}

float BSP_Get_Potentiometer_Percent(void) {
    if(!adc_buf) return 0.0f;
    // Potentiometer is at index 0
    return (float)adc_buf[0] / 4095.0f * 100.0f;
}

float BSP_Get_Thermistor_TempC(void) {
    if(!adc_buf) return -273.0f;

    // --- SCHEMATIC CONFIGURATION ---
    // Top Resistor (R3) connected to VCC
    const float R_TOP = 10000.0f;
    // Bottom Fixed Resistor (R4) connected to GND (Parallel with Thermistor)
    const float R_BOTTOM_FIXED = 10000.0f;

    // Thermistor Parameters
    const float BETA = 3950.0f;
    const float R0 = 10000.0f;       // Resistance at 25C
    const float T0_KELVIN = 298.15f; // 25C in Kelvin

    uint16_t adc_val = adc_buf[1]; // Index 1 is Thermistor

    // Safety checks
    if(adc_val == 0) return -273.0f;
    if(adc_val >= 4095) return -273.0f; // Prevent div by zero

    // 1. Calculate the Equivalent Resistance of the bottom part (R4 || Thermistor)
    // Formula derived from voltage divider: V_out = V_in * (R_eq / (R_top + R_eq))
    // Transformed to find R_eq:
    float r_equivalent = R_TOP * ((float)adc_val / (4095.0f - (float)adc_val));

    // 2. Extract Thermistor Resistance from the parallel combination
    // 1/R_eq = 1/R_fixed + 1/R_thermistor
    // Therefore: 1/R_thermistor = 1/R_eq - 1/R_fixed

    // If r_equivalent is >= R_BOTTOM_FIXED, it means the thermistor is open (inf resistance)
    if (r_equivalent >= R_BOTTOM_FIXED) return -273.0f;

    float r_thermistor = 1.0f / ( (1.0f / r_equivalent) - (1.0f / R_BOTTOM_FIXED) );

    // 3. Steinhart-Hart (Beta) Equation
    float steinhart;
    steinhart = r_thermistor / R0;          // (R/Ro)
    steinhart = logf(steinhart);            // ln(R/Ro)
    steinhart /= BETA;                      // 1/B * ln(R/Ro)
    steinhart += 1.0f / T0_KELVIN;          // + (1/To)
    steinhart = 1.0f / steinhart;           // Invert
    steinhart -= 273.15f;                   // Convert to Celsius

    return steinhart;
}

uint16_t BSP_Get_Photo_Raw(void) {
    if(!adc_buf) return 0;
    // Phototransistor is at index 2
    return adc_buf[2];
}
