#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Función para intercambiar dos elementos
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Función para particionar el arreglo
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);
    
    for (int j = low; j <= high - 1; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Implementación de Quick Select usando Divide y Vencerás
int quickSelect(int arr[], int low, int high, int k) {
    if (low <= high) {
        int pi = partition(arr, low, high);
        
        if (pi == k - 1) {
            return arr[pi];
        }
        else if (pi > k - 1) {
            return quickSelect(arr, low, pi - 1, k);
        }
        else {
            return quickSelect(arr, pi + 1, high, k);
        }
    }
    return -1;
}

// Función para generar un arreglo aleatorio
void generarArregloAleatorio(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

// Función para medir tiempo con mayor precisión
double medirTiempoQuickSelect(int arr[], int n, int k, int* resultado) {
    // Crear una copia del arreglo para no modificar el original
    int* copia = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        copia[i] = arr[i];
    }
    
    // Medir tiempo con clock() para mayor precisión
    clock_t inicio = clock();
    
    // Ejecutar múltiples veces para obtener un tiempo medible
    for (int iter = 0; iter < 1000; iter++) {
        // Restaurar la copia para cada iteración
        for (int i = 0; i < n; i++) {
            copia[i] = arr[i];
        }
        *resultado = quickSelect(copia, 0, n - 1, k);
    }
    
    clock_t fin = clock();
    free(copia);
    
    return ((double)(fin - inicio)) / CLOCKS_PER_SEC / 1000.0; // Tiempo promedio por ejecución
}

// Función para mostrar el menú
void mostrarMenu() {
    printf("\n=== QUICK SELECT - k-esimo elemento mas pequeno ===\n");
    printf("1. Probar con 100 elementos\n");
    printf("2. Probar con 1000 elementos\n");
    printf("3. Probar con 100000 elementos\n");
    printf("4. Salir\n");
    printf("Seleccione una opcion: ");
}

int main() {
    srand(time(NULL));
    int opcion, k;
    
    printf("NOTA: Los tiempos se miden ejecutando el algoritmo 1000 veces y promediando.\n");
    
    do {
        mostrarMenu();
        scanf("%d", &opcion);
        
        if (opcion >= 1 && opcion <= 3) {
            printf("Ingrese el valor de k: ");
            scanf("%d", &k);
            
            if (k <= 0) {
                printf("Error: k debe ser mayor que 0\n");
                continue;
            }
        }
        
        switch (opcion) {
            case 1: {
                int n = 100;
                int arr_original[100];
                int resultado;
                
                generarArregloAleatorio(arr_original, n);
                
                double tiempo = medirTiempoQuickSelect(arr_original, n, k, &resultado);
                
                printf("\n--- Resultados para %d elementos ---\n", n);
                if (resultado != -1) {
                    printf("El %d-esimo elemento mas pequeno es: %d\n", k, resultado);
                } else {
                    printf("Error: k esta fuera de rango\n");
                }
                printf("Tiempo de ejecucion promedio: %.8f segundos\n", tiempo);
                printf("Tiempo en microsegundos: %.2f μs\n", tiempo * 1000000);
                break;
            }
            
            case 2: {
                int n = 1000;
                int arr_original[1000];
                int resultado;
                
                generarArregloAleatorio(arr_original, n);
                
                double tiempo = medirTiempoQuickSelect(arr_original, n, k, &resultado);
                
                printf("\n--- Resultados para %d elementos ---\n", n);
                if (resultado != -1) {
                    printf("El %d-esimo elemento mas pequeno es: %d\n", k, resultado);
                } else {
                    printf("Error: k esta fuera de rango\n");
                }
                printf("Tiempo de ejecucion promedio: %.8f segundos\n", tiempo);
                printf("Tiempo en microsegundos: %.2f μs\n", tiempo * 1000000);
                break;
            }
            
            case 3: {
                int n = 100000;
                int* arr_original = (int*)malloc(n * sizeof(int));
                int resultado;
                
                if (arr_original == NULL) {
                    printf("Error: No se pudo asignar memoria\n");
                    break;
                }
                
                generarArregloAleatorio(arr_original, n);
                
                // Para arreglos grandes, ejecutar menos iteraciones
                int* copia = (int*)malloc(n * sizeof(int));
                for (int i = 0; i < n; i++) {
                    copia[i] = arr_original[i];
                }
                
                clock_t inicio = clock();
                resultado = quickSelect(copia, 0, n - 1, k);
                clock_t fin = clock();
                
                double tiempo = ((double)(fin - inicio)) / CLOCKS_PER_SEC;
                
                printf("\n--- Resultados para %d elementos ---\n", n);
                if (resultado != -1) {
                    printf("El %d-esimo elemento mas pequeno es: %d\n", k, resultado);
                } else {
                    printf("Error: k esta fuera de rango\n");
                }
                printf("Tiempo de ejecucion: %.6f segundos\n", tiempo);
                printf("Tiempo en milisegundos: %.2f ms\n", tiempo * 1000);
                
                free(arr_original);
                free(copia);
                break;
            }
            
            case 4:
                printf("¡Hasta luego!\n");
                break;
                
            default:
                printf("Opcion no valida. Por favor, seleccione 1-4.\n");
        }
        
    } while (opcion != 4);
    
    return 0;
}


