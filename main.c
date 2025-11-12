/*
------------------------------------------------------------
Autor: Rocio Nicole Manzanedo Punto
Fecha: 11-11-2025
Proyecto: Laboratorio 8 - POSIX Threads
Descripción:
Programa que utiliza hilos (pthread) para:
  1. Imprimir el nombre del usuario.
  2. Calcular el i-ésimo número de Fibonacci (recursivo).
  3. Salir finalizando todos los hilos activos.

Tiempo invertido: 1h
------------------------------------------------------------
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <ctype.h>

#define NUM_THREADS 100

pthread_t threads[NUM_THREADS];   // Arreglo para almacenar los hilos creados
int thread_counter = 0;           // Contador de hilos creados
int running = 1;                  // Bandera para mantener el programa activo


// Función de Fibonacci
int fibonacci(int n) {
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

// ejecuta cada hilo de Fibonacci
void* thread_fibonacci(void* arg) {
    int id = thread_counter - 1;    // ID del hilo
    int n = *((int*)arg);
    free(arg);                      // Liberar la memoria reservada
    int result = fibonacci(n);
    printf("Thread ID: %d - Fibonacci Number for %d: %d\n", id, n, result);
    pthread_exit(NULL);
}

// ejecuta cada hilo que imprime el nombre
void* thread_print_name(void* arg) {
    int id = thread_counter - 1;    // ID del hilo
    printf("Thread ID: %d - My name is Rosa!\n", id);
    pthread_exit(NULL);
}

// cancela todos los hilos activos
void cancel_all_threads() {
    for (int i = 0; i < thread_counter; i++) {
        pthread_cancel(threads[i]);
    }
    printf("\nAll threads have been terminated. Exiting program...\n");
}

int main() {
    int choice;

    while (running) {
        printf("\nEnter your choice:\n");
        printf("1. Print name.\n");
        printf("2. Print i-th Fibonacci number.\n");
        printf("3. Exit program.\n");

        if (scanf("%d", &choice) != 1) {
            // Si la entrada no es un número entero
            printf("Invalid input! Please enter a number between 1 and 3.\n");
            while (getchar() != '\n'); // limpiar buffer
            continue;
        }

        if (choice == 1) {
            // Crear hilo para imprimir el nombre
            if (thread_counter < NUM_THREADS) {
                pthread_create(&threads[thread_counter++], NULL, thread_print_name, NULL);
            } else {
                printf("Maximum number of threads reached.\n");
            }

        } else if (choice == 2) {
            printf("Enter the position for Fibonacci number: ");
            int* n = malloc(sizeof(int));
            if (scanf("%d", n) != 1 || *n < 0) {
                printf("Invalid input! Please enter a positive integer.\n");
                free(n);
                while (getchar() != '\n');
                continue;
            }

            if (thread_counter < NUM_THREADS) {
                pthread_create(&threads[thread_counter++], NULL, thread_fibonacci, n);
            } else {
                printf("Maximum number of threads reached.\n");
                free(n);
            }

        } else if (choice == 3) {
            // cancela todos los hilos y terminar
            running = 0;
            cancel_all_threads();
            break;

        } else {
            printf("Invalid option! Please enter 1, 2, or 3.\n");
        }
    }

    // Esperar que los hilos terminen correctamente
    for (int i = 0; i < thread_counter; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

