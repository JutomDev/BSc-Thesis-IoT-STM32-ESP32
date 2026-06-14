#include "ds18b20.h"

// --- Private: Microsecond Delay (DWT) ---
static void delay_us(uint32_t us) {
    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = (HAL_RCC_GetHCLKFreq() / 1000000) * us;
    while ((DWT->CYCCNT - start) < ticks);
}

// --- Private: GPIO Control ---
static void Set_Pin_Output(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DS_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD; // Open Drain1
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(DS_PORT, &GPIO_InitStruct);
}

static void Set_Pin_Input(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DS_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL; // Pull-up is external
    HAL_GPIO_Init(DS_PORT, &GPIO_InitStruct);
}

// --- Private: 1-Wire Primitives ---
static uint8_t OneWire_Reset(void) {
    uint8_t response = 0;
    Set_Pin_Output();
    HAL_GPIO_WritePin(DS_PORT, DS_PIN, GPIO_PIN_RESET);
    delay_us(480);
    Set_Pin_Input(); // Release line
    delay_us(80);

    if (!(HAL_GPIO_ReadPin(DS_PORT, DS_PIN))) response = 1; // Presence detected
    else response = 0;

    delay_us(400);
    return response;
}

static void OneWire_WriteByte(uint8_t data) {
    Set_Pin_Output();
    for (int i=0; i<8; i++) {
        HAL_GPIO_WritePin(DS_PORT, DS_PIN, GPIO_PIN_RESET);
        if ((data >> i) & 0x01) {
            // Write 1
            delay_us(2); // Low for 2us
            Set_Pin_Input(); // Release
            delay_us(60);
            Set_Pin_Output();
        } else {
            // Write 0
            delay_us(60); // Low for 60us
            Set_Pin_Input(); // Release
            delay_us(2);
            Set_Pin_Output();
        }
    }
}

static uint8_t OneWire_ReadByte(void) {
    uint8_t value = 0;
    for (int i=0; i<8; i++) {
        Set_Pin_Output();
        HAL_GPIO_WritePin(DS_PORT, DS_PIN, GPIO_PIN_RESET);
        delay_us(2);
        Set_Pin_Input(); // Release
        delay_us(10);    // Wait for sample

        if (HAL_GPIO_ReadPin(DS_PORT, DS_PIN)) {
            value |= (1 << i);
        }
        delay_us(50);
    }
    return value;
}

// --- Public Implementation ---

void DS18B20_Init(void) {
    // Enable DWT for delays
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

void DS18B20_StartConversion(void) {
    OneWire_Reset();
    OneWire_WriteByte(0xCC); // Skip ROM
    OneWire_WriteByte(0x44); // Convert T
}

float DS18B20_ReadTemp(void) {
    uint8_t temp_lsb, temp_msb;
    int16_t temp;

    OneWire_Reset();
    OneWire_WriteByte(0xCC); // Skip ROM
    OneWire_WriteByte(0xBE); // Read Scratchpad

    temp_lsb = OneWire_ReadByte();
    temp_msb = OneWire_ReadByte();

    temp = (temp_msb << 8) | temp_lsb;
    return (float)temp / 16.0f;
}
