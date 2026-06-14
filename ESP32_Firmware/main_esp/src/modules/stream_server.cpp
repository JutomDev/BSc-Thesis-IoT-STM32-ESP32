#include <Arduino.h>
#include <WiFi.h>
#include "modules/stream_server.h"
#include "modules/camera_driver.h"

// Serwer TCP na porcie 81 do streamingu wideo
WiFiServer streamServer(81);

static void videoTask(void * pvParameters) {
    Serial.println("[Stream] Zadanie wideo wystartowało na Rdzeniu 0");
    
    while(1) {
        WiFiClient client = streamServer.available();
        
        if (client) {
            Serial.println("[Stream] Klient połączony");
            client.println("HTTP/1.1 200 OK");
            client.println("Content-Type: multipart/x-mixed-replace; boundary=frame");
            client.println();

            while (client.connected()) {
                camera_fb_t *fb = getCameraFrame();
                if (!fb) {
                    Serial.println("[Stream] Błąd kamery");
                    delay(100);
                    continue;
                }

                client.println("--frame");
                client.printf("Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n", fb->len);
                client.write(fb->buf, fb->len);
                client.println(); 
                
                returnCameraFrame(fb);
                
                // limit FPS
                vTaskDelay(pdMS_TO_TICKS(50)); 
            }
            Serial.println("[Stream] Klient rozłączony");
        }
        // oddaj procesor na 200ms, gdy nikt nie ogląda
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}

// --- FUNKCJA PUBLICZNA ---
void initStreamServer() {
    streamServer.begin();
    
    xTaskCreatePinnedToCore(
        videoTask,   // Funkcja powyżej
        "VideoTask", // Nazwa dla debuggera
        4096,        // RAM dla zadania
        NULL,        // Parametry
        1,           // Priorytet
        NULL,        // Handle
        0            // Rdzeń 0 (Dedykowany dla wideo)
    );
    
    Serial.println("[Stream] Serwer gotowy na porcie 81");
}