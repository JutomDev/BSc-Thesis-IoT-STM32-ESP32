#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include "modules/web_server.h"
#include "modules/web_static.h"
#include "shared_data.h"

// Konfiguracja WiFi
const char* ap_ssid = "ESP32S3";
const char* ap_pass = "12345678";

AsyncWebServer server(80);

// HTML Processor
String processor(const String& var){
    return String(); // Placeholder
}

void initWebServer() {
    // 1. Set Access Point Mode (Create own WiFi)
    WiFi.mode(WIFI_AP);
    //  Configure AP (SSID, Password)
    //  Default IP will be: 192.168.4.1
    WiFi.softAP(ap_ssid, ap_pass);
    //  Wait for AP to start
    delay(100);

    Serial.println("\n--- ACCESS POINT STARTED ---");
    Serial.print("SSID: "); Serial.println(ap_ssid);
    Serial.print("Pass: "); Serial.println(ap_pass);
    
    IPAddress ip = WiFi.softAPIP();
    Serial.print("UI Panel:     http://"); Serial.println(ip); // Usually 192.168.4.1
    Serial.print("Video Stream: http://"); Serial.print(ip); Serial.println(":81/stream");
    
    // 2. HTTP Routes

    // Main Page
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/html", index_html, processor);
    });

    // CSS
    server.on("/style.css", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send_P(200, "text/css", index_css);
    });

    // Command Endpoint (e.g. /send?id=1&val=200)
    server.on("/send", HTTP_GET, [](AsyncWebServerRequest *request){
        if (request->hasParam("id") && request->hasParam("val")) {
            int id = request->getParam("id")->value().toInt();
            int val = request->getParam("val")->value().toInt();
            globalData.sendCommand((uint8_t)id, (int32_t)val);
            request->send(200, "text/plain", "CMD_OK");
        } else {
            request->send(400, "text/plain", "MISSING_PARAMS");
        }
    });

    // JSON Data API
    server.on("/data", HTTP_GET, [](AsyncWebServerRequest *request){
        Telemetry_Data_t t = globalData.getTelemetry();

        float vol = isnan(t.motor_voltage) ? 0.0 : t.motor_voltage;
        float pos_real = (float)t.motor_pos_abs / 100.0f;

        String json = "{";
        json += "\"uptime\":" + String(t.uptime_ms / 1000.0, 1) + ",";
        json += "\"pot\":" + String(t.pot_percent, 1) + ",";
        json += "\"photo\":" + String(t.light_raw) + ",";
        json += "\"temp_pcb\":" + String(t.temp_pcb, 1) + ",";
        json += "\"temp_ds\":" + String(t.temp_ds18, 1) + ",";
        json += "\"pitch\":" + String(t.pitch, 1) + ",";
        json += "\"roll\":" + String(t.roll, 1) + ",";
        json += "\"yaw\":" + String(t.yaw, 1) + ",";
        json += "\"enc\":" + String(t.enc_count) + ",";
        
        char key = (t.current_key >= 32 && t.current_key <= 126) ? (char)t.current_key : '-';
        json += "\"key\":\"" + String(key) + "\",";
        
        json += "\"volt\":" + String(vol, 1) + ",";
        
        // Wysyłamy float z 2 miejscami po przecinku (np. 180.50)
        json += "\"pos\":" + String(pos_real, 2) + ","; 
        
        json += "\"m_run\":" + String(t.motor_is_running) + ",";
        json += "\"err\":" + String(t.error_flags);
        json += "}";
        
        request->send(200, "application/json", json);
    });

    server.begin();
}

bool isWiFiConnected() {
    return (WiFi.softAPgetStationNum() > 0);
}