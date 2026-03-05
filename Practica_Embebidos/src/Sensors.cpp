/**
 * @file Sensors.cpp
 * @brief Implementación de las funciones relacionadas con sensores.
 *
 * @details
 * Este archivo contiene la implementación de las funciones encargadas
 * de inicializar y actualizar los sensores del sistema.
 *
 * También se definen las variables globales utilizadas para almacenar
 * las lecturas de temperatura, humedad, luz y gas.
 *
 * Estas variables son utilizadas posteriormente por las tareas
 * asíncronas y la máquina de estados del sistema.
 *
 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */

#include "Sensors.h"

/**
 * @brief Variable global que almacena la temperatura actual.
 */
float temperatura = 0;

/**
 * @brief Variable global que almacena la humedad actual.
 */
float humedad = 0;

/**
 * @brief Nivel de iluminación detectado por el sensor LDR.
 */
int luz = 0;

/**
 * @brief Estado del sensor de gas.
 */
bool gas = false;

/**
 * @brief Instancia del sensor DHT.
 *
 * Se inicializa utilizando los parámetros definidos en Config.h.
 */
DHT dht(DHTPIN, DHTTYPE);

/**
 * @brief Inicializa los sensores del sistema.
 *
 * @details
 * Se inicia la comunicación con el sensor DHT utilizando
 * la función begin() de la librería correspondiente.
 */
void SensorsInit() {
    dht.begin();
}

/**
 * @brief Actualiza el estado del sensor de gas.
 *
 * @details
 * Lee el estado del pin asociado al botón de gas.
 *
 * La lógica utilizada considera que el botón está activo
 * cuando el pin se encuentra en estado LOW.
 */
void UpdateGas() {
    gas = digitalRead(BTN_GAS) == LOW;
}