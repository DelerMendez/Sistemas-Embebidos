/**
 * @file Sensors.h
 * @brief Definición de variables y funciones para la gestión de sensores del sistema.
 *
 * @details
 * Este módulo se encarga de declarar las variables globales asociadas a los sensores
 * utilizados en el sistema embebido. También define las funciones necesarias para
 * inicializar y actualizar el estado de dichos sensores.
 *
 * Los sensores utilizados son:
 * - Sensor de temperatura y humedad DHT
 * - Sensor de luz (LDR mediante entrada analógica)
 * - Sensor de gas simulado mediante botón
 *
 * Las variables globales permiten compartir la información de los sensores entre
 * distintos módulos del sistema como la máquina de estados y las tareas asíncronas.
 *
 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */

#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include "DHT.h"
#include "Config.h"

/**
 * @brief Temperatura actual medida por el sensor DHT.
 *
 * Variable global que almacena la última lectura de temperatura
 * obtenida desde el sensor DHT.
 */
extern float temperatura;

/**
 * @brief Humedad relativa medida por el sensor DHT.
 *
 * Contiene el valor más reciente de humedad relativa
 * obtenido del sensor.
 */
extern float humedad;

/**
 * @brief Nivel de iluminación ambiental.
 *
 * Representa el porcentaje de luz detectado por el sensor LDR.
 * El valor es calculado a partir de una lectura ADC y convertido
 * a un rango de 0 a 100%.
 */
extern int luz;

/**
 * @brief Estado del sensor de gas.
 *
 * Variable booleana que indica si se ha detectado presencia de gas.
 * En este sistema se simula mediante un botón.
 */
extern bool gas;

/**
 * @brief Objeto global del sensor DHT.
 *
 * Este objeto permite interactuar con el sensor de temperatura
 * y humedad.
 */
extern DHT dht;

/**
 * @brief Inicializa los sensores del sistema.
 *
 * @details
 * Esta función realiza la configuración inicial necesaria para
 * comenzar a utilizar los sensores, principalmente iniciando
 * la comunicación con el sensor DHT.
 *
 * Debe ejecutarse durante la fase de configuración del sistema
 * (setup del Arduino).
 */
void SensorsInit();

/**
 * @brief Actualiza el estado del sensor de gas.
 *
 * @details
 * Lee el estado del botón asociado al sensor de gas y actualiza
 * la variable global correspondiente.
 *
 * Si el botón está presionado se interpreta como presencia de gas.
 */
void UpdateGas();

#endif