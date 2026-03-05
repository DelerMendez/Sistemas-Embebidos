/**
 * @file Task.h
 * @brief Declaración de las tareas asíncronas del sistema.
 *
 * @details
 * Este módulo define las funciones encargadas de inicializar
 * y actualizar las tareas asíncronas utilizadas en el sistema.
 *
 * Las tareas permiten ejecutar acciones periódicas sin bloquear
 * el programa principal, como por ejemplo:
 *
 * - Lectura de sensores
 * - Cálculo de valores derivados
 * - Visualización de información en consola
 *
 * Se utiliza la librería AsyncTaskLib para la programación
 * basada en tareas periódicas.
 *
 * @author
 * Deler Santiago Mendez Mendez
 * Nathalia Sofia Piamba Trullo  
 * Danny Alejandro Ramirez Montenegro
 */
#ifndef TASK_H
#define TASK_H

#include <Arduino.h>
#include "AsyncTaskLib.h"

/**
 * @brief Inicializa todas las tareas del sistema.
 *
 * @details
 * Esta función arranca cada una de las tareas definidas,
 * permitiendo que comiencen su ejecución periódica.
 */
void TasksInit();

/**
 * @brief Actualiza el estado de las tareas.
 *
 * @details
 * Debe ejecutarse continuamente dentro del loop principal
 * del programa para permitir que las tareas se ejecuten
 * cuando corresponda según su temporización.
 */
void TasksUpdate();

#endif