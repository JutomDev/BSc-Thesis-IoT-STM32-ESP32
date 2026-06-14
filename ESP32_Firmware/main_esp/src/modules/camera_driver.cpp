#include "modules/camera_driver.h"
#include "config_pins.h"

// Funkcja inicjalizująca
bool initCamera() {
    camera_config_t config;

    // Przypisanie pinów z pliku config_pins.h
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer = LEDC_TIMER_0;
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;
    config.pin_xclk = XCLK_GPIO_NUM;
    config.pin_pclk = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href = HREF_GPIO_NUM;
    config.pin_sccb_sda = SIOD_GPIO_NUM;
    config.pin_sccb_scl = SIOC_GPIO_NUM;
    config.pin_pwdn = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    
    // Częstotliwość zegara
    config.xclk_freq_hz = 10000000;

    // Ustawienia Jakości Obrazu
    config.pixel_format = PIXFORMAT_JPEG; // Wymagane do streamingu wideo
    
    // Rozdzielczość:
    // FRAMESIZE_VGA = 640x480 (Płynne)
    // FRAMESIZE_SVGA = 800x600 (Dobra jakość)
    // FRAMESIZE_HD = 1280x720 (Może klatkować przy słabym WiFi)
    config.frame_size = FRAMESIZE_SVGA; 
    
    config.jpeg_quality = 12; // 0-63 (niżej = lepsza jakość). 10-12 to złoty środek.
    config.fb_count = 2;      // Podwójne buforowanie (kluczowe dla płynności wideo!)
    
    // Specyficzne dla ESP32-S3 (wykorzystanie PSRAM)
    if(psramFound()){
        config.grab_mode = CAMERA_GRAB_LATEST; // Zawsze bierz najnowszą klatkę
    } else {
        // Jeśli nie wykryto PSRAM, ograniczamy jakość
        config.frame_size = FRAMESIZE_VGA;
        config.fb_count = 1;
    }

    // Start Kamery
    esp_err_t err = esp_camera_init(&config);
    if (err != ESP_OK) {
        Serial.printf("Błąd inicjalizacji kamery: 0x%x\n", err);
        return false;
    }

    // Dostrajanie Sensora 
    sensor_t * s = esp_camera_sensor_get();
    if (s != NULL) {
        s->set_brightness(s, 1); // Jasność (-2 to 2)
        s->set_saturation(s, 0); // Nasycenie (-2 to 2)
    }

    Serial.println("Kamera OV3660 zainicjalizowana poprawnie!");
    return true;
}

// Pobieranie klatki
camera_fb_t* getCameraFrame() {
    return esp_camera_fb_get();
}

// Oddawanie klatki (zwolnienie pamięci)
void returnCameraFrame(camera_fb_t* fb) {
    esp_camera_fb_return(fb);
}