#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Funcion para combinar y contar inversiones durante la fusion
long long mergeAndCount(int arr[], int temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;
    long long inv_count = 0;
    
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
            inv_count += (mid - i + 1);
        }
    }
    
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    
    while (j <= right) {
        temp[k++] = arr[j++];
    }
    
    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
    
    return inv_count;
}

// Funcion principal de Divide y Venceras para contar inversiones
long long countInversionsDaC(int arr[], int temp[], int left, int right) {
    long long inv_count = 0;
    
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        inv_count += countInversionsDaC(arr, temp, left, mid);
        inv_count += countInversionsDaC(arr, temp, mid + 1, right);
        inv_count += mergeAndCount(arr, temp, left, mid, right);
    }
    
    return inv_count;
}

// Funcion wrapper que NO modifica el arreglo original
long long countInversions(int arr[], int n) {
    // Crear copia para no modificar el original
    int* arr_copy = (int*)malloc(n * sizeof(int));
    int* temp = (int*)malloc(n * sizeof(int));
    
    for (int i = 0; i < n; i++) {
        arr_copy[i] = arr[i];
    }
    
    long long result = countInversionsDaC(arr_copy, temp, 0, n - 1);
    
    free(arr_copy);
    free(temp);
    return result;
}

// Funcion para generar arreglo aleatorio
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;
    }
}

int main() {
    srand(time(NULL));
    int opcion;
    
    printf("=== CONTADOR DE INVERSIONES ===\n");
    printf("Inversion: par i<j donde arr[i] > arr[j]\n\n");
    
    do {
        printf("Seleccione el tamano del arreglo:\n");
        printf("1. 100 elementos\n");
        printf("2. 1000 elementos\n");
        printf("3. 100000 elementos\n");
        printf("4. Salir\n");
        printf("Opcion: ");
        scanf("%d", &opcion);
        
        if (opcion >= 1 && opcion <= 3) {
            int n;
            switch(opcion) {
                case 1: n = 100; break;
                case 2: n = 1000; break;
                case 3: n = 100000; break;
            }
            
            printf("\nGenerando arreglo de %d elementos aleatorios...\n", n);
            int* arr = (int*)malloc(n * sizeof(int));
            generateRandomArray(arr, n);
            
            printf("Contando inversiones...\n");
            clock_t start = clock();
            long long inversions = countInversions(arr, n);
            clock_t end = clock();
            
            double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
            
            printf("\nRESULTADOS:\n");
            printf("- Elementos: %d\n", n);
            printf("- Inversiones encontradas: %lld\n", inversions);
            printf("- Tiempo de ejecucion: %.6f segundos\n", time_taken);
            printf("- Tiempo de ejecucion: %.3f milisegundos\n\n", time_taken * 1000);
            
            free(arr);
        } else if (opcion != 4) {
            printf("Opcion no valida. Intente de nuevo.\n");
        }
        
    } while (opcion != 4);
    
    printf("Programa terminado.\n");
    return 0;
}