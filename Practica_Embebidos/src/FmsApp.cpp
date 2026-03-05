/**
 * @file FmsApp.cpp
 * @brief Implementación de la máquina de estados finita (FSM).
 *
 * @details
 * Este archivo implementa la lógica principal del sistema mediante
 * una máquina de estados finita. Cada estado representa un modo de
 * operación del sistema de monitoreo ambiental.
 *
 * Dependiendo de las condiciones de sensores o eventos de usuario,
 * el sistema cambia entre estados como monitoreo, alerta o alarma.

 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */

#include <Arduino.h>
#include "Config.h"

/// Instancia global de la máquina de estados
StateMachine machine(6, 15);

/// Contador de intentos para escalar a estado de alarma
int intentos = 0;

/// Marca de tiempo usada para controlar transiciones por tiempo
unsigned long tiempoCambio = 0;

/**
 * @brief Apaga todos los LEDs del sistema.
 */
void apagarLeds(){
  digitalWrite(LED_R, LOW);
  digitalWrite(LED_G, LOW);
  digitalWrite(LED_B, LOW);
}

/**
 * @brief Genera parpadeo no bloqueante en un LED.
 *
 * @param pin Pin del LED.
 * @param onT Tiempo encendido (ms).
 * @param offT Tiempo apagado (ms).
 */
void blink(int pin, int onT, int offT){
  static unsigned long t = 0;
  static bool estado = false;
  static int intervalo = onT;

  if (millis() - t >= intervalo){
    t = millis();
    estado = !estado;
    digitalWrite(pin, estado);
    intervalo = estado ? onT : offT;
  }
}

/// Comportamientos de cada estado
void estadoInicio(){ blink(LED_G, 200, 200); }
void estadoMonTemp(){ digitalWrite(LED_G, HIGH); }
void estadoMonHum(){ digitalWrite(LED_G, HIGH); }
void estadoMonLuz(){ digitalWrite(LED_G, HIGH); }
void estadoAlerta(){ blink(LED_B, 500, 900); }
void estadoAlarma(){ blink(LED_R, 100, 300); }

/**
 * @brief Inicializa la FSM configurando estados y transiciones.
 */
void initFSM(){

  machine.AddTransition(INICIO, MON_TEMP, [](){ return boton; });

  machine.AddTransition(MON_TEMP, MON_HUM, [](){ return millis() - tiempoCambio > 4000; });
  machine.AddTransition(MON_HUM, MON_TEMP, [](){ return millis() - tiempoCambio > 3000; });

  machine.AddTransition(MON_TEMP, MON_LUZ, [](){
    return (millis() - tiempoCambio > 2000) && gas;
  });

  machine.AddTransition(MON_LUZ, MON_TEMP, [](){ return millis() - tiempoCambio > 5000; });

  machine.AddTransition(MON_TEMP, ALERTA, [](){ return temperatura > 25; });
  machine.AddTransition(MON_HUM, ALERTA, [](){ return humedad < 60; });
  machine.AddTransition(MON_LUZ, ALERTA, [](){ return luz < 60; });

  machine.AddTransition(ALERTA, MON_TEMP, [](){ return millis() - tiempoCambio > 3000; });

  machine.AddTransition(ALERTA, ALARMA, [](){
    if (temperatura > 30) intentos++;
    return intentos >= 3;
  });

  machine.AddTransition(ALARMA, INICIO, [](){
    if (boton) { intentos = 0; return true; }
    return false;
  });

  machine.SetOnEntering(MON_TEMP, [](){ tiempoCambio = millis(); apagarLeds(); });
  machine.SetOnEntering(MON_HUM,  [](){ tiempoCambio = millis(); apagarLeds(); });
  machine.SetOnEntering(MON_LUZ,  [](){ tiempoCambio = millis(); apagarLeds(); });
  machine.SetOnEntering(ALERTA,   [](){ tiempoCambio = millis(); intentos = 0; apagarLeds(); });
  machine.SetOnEntering(INICIO,   [](){ apagarLeds(); });
  machine.SetOnEntering(ALARMA,   [](){ apagarLeds(); });

  machine.SetState(INICIO, true, true);
}

/**
 * @brief Ejecuta la máquina de estados.
 */
void runFSM() {
  machine.Update();

  switch(machine.GetState()){
    case INICIO:   estadoInicio();   break;
    case MON_TEMP: estadoMonTemp();  break;
    case MON_HUM:  estadoMonHum();   break;
    case MON_LUZ:  estadoMonLuz();   break;
    case ALERTA:   estadoAlerta();   break;
    case ALARMA:   estadoAlarma();   break;
  }
}
