#ifndef DS18B20_H_
#define DS18B20_H_

#include "main.h"

// --- Config ---
#define DS_PORT DS18B20_GPIO_Port
#define DS_PIN  DS18B20_Pin

// --- Public Functions ---
void DS18B20_Init(void);
void DS18B20_StartConversion(void);
float DS18B20_ReadTemp(void);

#endif /* DS18B20_H_ */
