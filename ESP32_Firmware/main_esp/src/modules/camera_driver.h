#pragma once
#include <Arduino.h>
#include "esp_camera.h"

/**
 * @brief Inicjalizuje kamerę OV3660 z ustawieniami pod streaming.
 * @return true jeśli sukces, false jeśli błąd (np. brak kamery).
 */
bool initCamera();

/**
 * @brief Pobiera klatkę obrazu (zdjęcie) z bufora kamery.
 * WAŻNE: Po użyciu klatki musisz ją oddać funkcją returnCameraFrame!
 */
camera_fb_t* getCameraFrame();

/**
 * @brief Zwalnia pamięć po klatce obrazu.
 * Należy wywołać po wysłaniu obrazu przez WiFi.
 */
void returnCameraFrame(camera_fb_t* fb);