#pragma once

/**
 * @brief Inicjalizuje serwer streamingu wideo na porcie 81.
 * Wewnątrz tej funkcji tworzony jest osobny wątek (Task) na rdzeniu 0.
 */
void initStreamServer();