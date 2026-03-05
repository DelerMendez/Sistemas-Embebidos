/**
 * @file Config.h
 * @brief Configuración global del sistema.
 *
 * @details
 * Este archivo centraliza definiciones de hardware,
 * constantes, pines y variables globales utilizadas
 * en todo el sistema.

 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */

#ifndef CONFIG_H
#define CONFIG_H

#include "DHT.h"
#include "StateMachineLib.h"

#define DHTPIN 12
#define DHTTYPE DHT11

#define LDR_PIN 34

#define BTN 4
#define BTN_GAS 27

#define LED_R 5
#define LED_G 19
#define LED_B 21

extern DHT dht;
extern StateMachine machine;

enum States {
  INICIO,
  MON_TEMP,
  MON_HUM,
  MON_LUZ,
  ALERTA,
  ALARMA
};

extern float temperatura;
extern float humedad;
extern int luz;

extern bool boton;
extern bool gas;

extern int intentos;
extern unsigned long tiempoCambio;

#endif
