#pragma once

// Piny dla kamery na Seeed Xiao ESP32S3 (Expansion Board)

#define PWDN_GPIO_NUM     -1 
#define RESET_GPIO_NUM    -1 

#define XCLK_GPIO_NUM     10
#define SIOD_GPIO_NUM     40 // SDA (I2C)
#define SIOC_GPIO_NUM     39 // SCL (I2C)

#define Y9_GPIO_NUM       48
#define Y8_GPIO_NUM       11
#define Y7_GPIO_NUM       12
#define Y6_GPIO_NUM       14
#define Y5_GPIO_NUM       16
#define Y4_GPIO_NUM       18
#define Y3_GPIO_NUM       17
#define Y2_GPIO_NUM       15

#define VSYNC_GPIO_NUM    38
#define HREF_GPIO_NUM     47
#define PCLK_GPIO_NUM     13

#define EXT_I2C_SDA       5  // Pin D4
#define EXT_I2C_SCL       6  // Pin D5
#define EXT_I2C_ADDR      0x42