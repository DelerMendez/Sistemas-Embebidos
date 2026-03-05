/**
 * @file FmsApp.h
 * @brief Definición de la interfaz de la máquina de estados finita.
 *
 * @details
 * Este archivo declara las funciones encargadas de inicializar
 * y ejecutar la máquina de estados finita del sistema.
 *
 * La FSM controla el comportamiento del sistema de monitoreo
 * ambiental y gestiona los diferentes estados operativos.

 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */
#ifndef FMSAPP_H
#define FMSAPP_H

/**
 * @brief Inicializa la máquina de estados finita.
 *
 * @details
 * Configura las transiciones entre estados y establece
 * el estado inicial del sistema.
 */
void initFSM();

/**
 * @brief Ejecuta la máquina de estados.
 *
 * @details
 * Debe llamarse periódicamente desde el `loop()`
 * para evaluar transiciones y ejecutar acciones
 * asociadas al estado actual.
 */
void runFSM();

#endif
