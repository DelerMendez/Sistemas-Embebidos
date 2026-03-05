/**
 * @file main.cpp
 * @brief Archivo principal del programa para el sistema de monitoreo ambiental basado en Arduino.
 *
 * @details
 * Este archivo contiene las funciones principales del ciclo de ejecución de un programa
 * en Arduino: `setup()` y `loop()`. Aquí se realiza la inicialización del sistema,
 * incluyendo la configuración de pines, sensores, tareas y la máquina de estados finita (FSM).
 *
 * Posteriormente, en el ciclo principal (`loop()`), se ejecuta la lectura de entradas,
 * la actualización de tareas periódicas y la ejecución de la máquina de estados que
 * controla el comportamiento del sistema.
 *
 * El sistema permite monitorear variables ambientales como temperatura, humedad y luz,
 * además de gestionar eventos como alertas y alarmas mediante una FSM.

 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */

#include <Arduino.h>
#include "Config.h"
#include "Sensors.h"
#include "Task.h"
#include "FmsApp.h"

/**
 * @brief Función de inicialización del sistema.
 *
 * @details
 * Esta función se ejecuta una sola vez al iniciar el microcontrolador.
 * Se encarga de:
 *
 * - Inicializar la comunicación serial.
 * - Configurar los pines de entrada y salida.
 * - Inicializar sensores del sistema.
 * - Inicializar las tareas programadas.
 * - Inicializar la máquina de estados finita (FSM).
 */
void setup() {
  Serial.begin(115200); ///< Inicializa la comunicación serial.

  /// Configuración de los pines de los LEDs
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);

  /// Configuración de botones con resistencia pull‑up interna
  pinMode(BTN, INPUT_PULLUP);
  pinMode(BTN_GAS, INPUT_PULLUP);

  /// Inicialización de sensores
  initSensors();

  /// Inicialización del sistema de tareas
  initTasks();

  /// Inicialización de la máquina de estados
  initFSM();
}

/**
 * @brief Bucle principal del programa.
 *
 * @details
 * Este ciclo se ejecuta continuamente después de `setup()`.
 * Aquí se coordinan las principales tareas del sistema:
 *
 * 1. Lectura de botones.
 * 2. Actualización de tareas periódicas.
 * 3. Ejecución de la máquina de estados finita.
 */
void loop() {
  /// Lectura de botones
  readButtonStates();

  /// Actualización de tareas
  updateTasks();

  /// Ejecución de la FSM
  runFSM();
}
