/**
 * @file Task.cpp
 * @brief Implementación de las tareas asíncronas del sistema.
 *
 * @details
 * Este módulo implementa diferentes tareas periódicas encargadas
 * de realizar la lectura de sensores y mostrar información del
 * sistema en el monitor serial.
 *
 * Las tareas se ejecutan utilizando la librería AsyncTaskLib,
 * lo que permite programar acciones periódicas sin bloquear
 * la ejecución principal del programa.
 *
 * Las tareas implementadas son:
 *
 * - Lectura de temperatura
 * - Lectura de humedad
 * - Lectura de nivel de luz
 * - Visualización de información del sistema
 *
 * Cada tarea tiene su propio intervalo de ejecución.
 *
 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */

#include "Task.h"
#include "Sensors.h"
#include "FmsApp.h"

// -------- TAREAS --------

/**
 * @brief Tarea periódica de lectura de temperatura.
 *
 * @details
 * Lee la temperatura desde el sensor DHT cada 1500 ms
 * y actualiza la variable global correspondiente.
 */
AsyncTask taskTemp(1500, true, [](){
  temperatura = dht.readTemperature();
});

/**
 * @brief Tarea periódica de lectura de humedad.
 *
 * @details
 * Obtiene el valor de humedad relativa del sensor DHT
 * cada 1800 ms.
 */
AsyncTask taskHum(1800, true, [](){
  humedad = dht.readHumidity();
});

/**
 * @brief Tarea periódica de lectura de luz ambiental.
 *
 * @details
 * Lee el valor analógico del sensor LDR y lo convierte
 * a un porcentaje de iluminación en el rango de 0 a 100.
 */
AsyncTask taskLuz(1000, true, [](){

  /** Lectura analógica del sensor LDR */
  int adc = analogRead(LDR_PIN);

  /**
   * Conversión del valor ADC a porcentaje de iluminación.
   * El rango ADC (0-4095) se convierte a (0-100).
   */
  luz = map(adc, 0, 4095, 0, 100);
});

/**
 * @brief Tarea de visualización del estado del sistema.
 *
 * @details
 * Esta tarea imprime en el monitor serial:
 *
 * - Temperatura
 * - Humedad
 * - Nivel de luz
 * - Estado del sensor de gas
 * - Estado actual de la máquina de estados
 *
 * Se ejecuta cada 2000 ms.
 */
AsyncTask taskDisplay(2000, true, [](){

  Serial.println("==============================");

  Serial.print("Temperatura : ");
  Serial.print(temperatura);
  Serial.println(" C");

  Serial.print("Humedad     : ");
  Serial.print(humedad);
  Serial.println(" %");

  Serial.print("Luz         : ");
  Serial.print(luz);
  Serial.println(" %");

  Serial.print("Gas activo  : ");
  Serial.println(gas ? "SI" : "NO");

  Serial.print("Estado      : ");

  /**
   * Evaluación del estado actual de la máquina de estados.
   */
  switch(machine.GetState()){

    case INICIO:
      Serial.println("INICIO");
      break;

    case MON_TEMP:
      Serial.println("MON_TEMP");
      break;

    case MON_HUM:
      Serial.println("MON_HUM");
      break;

    case MON_LUZ:
      Serial.println("MON_LUZ");
      break;

    case ALERTA:
      Serial.println("ALERTA");
      break;

    case ALARMA:
      Serial.println("ALARMA");
      break;

    default:
      Serial.println("DESCONOCIDO");
      break;
  }

  Serial.println("==============================");
});

/**
 * @brief Inicializa todas las tareas.
 *
 * @details
 * Inicia la ejecución de cada tarea periódica
 * definida en este módulo.
 */
void TasksInit() {

    taskTemp.Start();
    taskHum.Start();
    taskLuz.Start();
    taskDisplay.Start();
}

/**
 * @brief Actualiza las tareas del sistema.
 *
 * @details
 * Esta función debe ejecutarse continuamente en el loop
 * principal del programa para permitir que las tareas
 * se ejecuten cuando corresponda según su temporización.
 */
void TasksUpdate() {

    taskTemp.Update();
    taskHum.Update();
    taskLuz.Update();
    taskDisplay.Update();
}