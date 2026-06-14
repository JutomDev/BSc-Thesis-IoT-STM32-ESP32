#pragma once
#include <Arduino.h>

/**
 * @brief Inicjalizuje połączenie WiFi oraz uruchamia serwer WWW.
 * * Funkcja ta:
 * 1. Łączy się z siecią WiFi zdefiniowaną w pliku .cpp
 * 2. Konfiguruje ścieżki (routes) dla strony głównej, CSS i streamu wideo.
 * 3. Uruchamia serwer nasłuchujący na porcie 80.
 */
void initWebServer();

/**
 * @brief (Opcjonalnie) Funkcja do sprawdzenia statusu WiFi
 * Przydatna, jeśli w loop() chcemy mrugać diodą gdy nie ma sieci.
 */
bool isWiFiConnected();