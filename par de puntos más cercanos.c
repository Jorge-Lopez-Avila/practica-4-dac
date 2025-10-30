#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <float.h>
#include <limits.h>

typedef struct {
    double x;
    double y;
} Punto;

// Función para calcular la distancia euclidiana entre dos puntos
double distancia(Punto p1, Punto p2) {
    return sqrt((p1.x - p2.x) * (p1.x - p2.x) + 
                (p1.y - p2.y) * (p1.y - p2.y));
}

// Función de comparación para ordenar por coordenada X
int compararX(const void* a, const void* b) {
    Punto* p1 = (Punto*)a;
    Punto* p2 = (Punto*)b;
    return (p1->x > p2->x) - (p1->x < p2->x);
}

// Función de comparación para ordenar por coordenada Y
int compararY(const void* a, const void* b) {
    Punto* p1 = (Punto*)a;
    Punto* p2 = (Punto*)b;
    return (p1->y > p2->y) - (p1->y < p2->y);
}

// Fuerza bruta para encontrar la distancia mínima entre puntos
double fuerzaBruta(Punto puntos[], int n, Punto* par1, Punto* par2) {
    double min_dist = DBL_MAX;
    
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dist = distancia(puntos[i], puntos[j]);
            if (dist < min_dist) {
                min_dist = dist;
                *par1 = puntos[i];
                *par2 = puntos[j];
            }
        }
    }
    return min_dist;
}

// Encuentra la distancia mínima en la franja central
double franjaMasCercana(Punto franja[], int size, double d, Punto* par1, Punto* par2) {
    double min_dist = d;
    
    // Ordenar puntos por coordenada Y
    qsort(franja, size, sizeof(Punto), compararY);
    
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size && (franja[j].y - franja[i].y) < min_dist; j++) {
            double dist = distancia(franja[i], franja[j]);
            if (dist < min_dist) {
                min_dist = dist;
                *par1 = franja[i];
                *par2 = franja[j];
            }
        }
    }
    return min_dist;
}

// Función principal Divide y Vencerás
double parMasCercanoDyC(Punto puntosX[], Punto puntosY[], int n, Punto* par1, Punto* par2) {
    // Caso base: usar fuerza bruta para pocos puntos
    if (n <= 3) {
        return fuerzaBruta(puntosX, n, par1, par2);
    }
    
    int mid = n / 2;
    Punto puntoMedio = puntosX[mid];
    
    // Dividir puntos en mitades izquierda y derecha
    Punto* puntosY_izq = malloc(mid * sizeof(Punto));
    Punto* puntosY_der = malloc((n - mid) * sizeof(Punto));
    
    int izq_idx = 0, der_idx = 0;
    for (int i = 0; i < n; i++) {
        if (puntosY[i].x <= puntoMedio.x && izq_idx < mid)
            puntosY_izq[izq_idx++] = puntosY[i];
        else
            puntosY_der[der_idx++] = puntosY[i];
    }
    
    Punto par1_izq, par2_izq, par1_der, par2_der;
    
    // Resolver recursivamente para ambas mitades
    double dist_izq = parMasCercanoDyC(puntosX, puntosY_izq, mid, &par1_izq, &par2_izq);
    double dist_der = parMasCercanoDyC(puntosX + mid, puntosY_der, n - mid, &par1_der, &par2_der);
    
    double dist_min = (dist_izq < dist_der) ? dist_izq : dist_der;
    Punto mejor_par1 = (dist_izq < dist_der) ? par1_izq : par1_der;
    Punto mejor_par2 = (dist_izq < dist_der) ? par2_izq : par2_der;
    
    // Construir la franja central
    Punto* franja = malloc(n * sizeof(Punto));
    int franja_size = 0;
    
    for (int i = 0; i < n; i++) {
        if (fabs(puntosY[i].x - puntoMedio.x) < dist_min) {
            franja[franja_size++] = puntosY[i];
        }
    }
    
    // Encontrar el par más cercano en la franja
    Punto par1_franja, par2_franja;
    double dist_franja = franjaMasCercana(franja, franja_size, dist_min, &par1_franja, &par2_franja);
    
    if (dist_franja < dist_min) {
        dist_min = dist_franja;
        mejor_par1 = par1_franja;
        mejor_par2 = par2_franja;
    }
    
    *par1 = mejor_par1;
    *par2 = mejor_par2;
    
    free(puntosY_izq);
    free(puntosY_der);
    free(franja);
    
    return dist_min;
}

// Función wrapper para el algoritmo Divide y Vencerás
double encontrarParMasCercano(Punto puntos[], int n, Punto* par1, Punto* par2) {
    // Crear copias ordenadas por X e Y
    Punto* puntosX = malloc(n * sizeof(Punto));
    Punto* puntosY = malloc(n * sizeof(Punto));
    
    for (int i = 0; i < n; i++) {
        puntosX[i] = puntos[i];
        puntosY[i] = puntos[i];
    }
    
    qsort(puntosX, n, sizeof(Punto), compararX);
    qsort(puntosY, n, sizeof(Punto), compararY);
    
    double resultado = parMasCercanoDyC(puntosX, puntosY, n, par1, par2);
    
    free(puntosX);
    free(puntosY);
    
    return resultado;
}

// Generar puntos aleatorios
void generarPuntosAleatorios(Punto puntos[], int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        puntos[i].x = (double)rand() / RAND_MAX * 1000.0;
        puntos[i].y = (double)rand() / RAND_MAX * 1000.0;
    }
}

// Función para mostrar el menú
void mostrarMenu() {
    printf("\n=== PAR DE PUNTOS MAS CERCANOS (Divide y Venceras) ===\n");
    printf("1. Probar con 10 puntos\n");
    printf("2. Probar con 100 puntos\n");
    printf("3. Probar con 1000 puntos\n");
    printf("4. Probar con 100000 puntos\n");
    printf("5. Salir\n");
    printf("Seleccione una opcion: ");
}

int main() {
    int opcion;
    int tamanios[] = {10, 100, 1000, 100000};
    
    do {
        mostrarMenu();
        scanf("%d", &opcion);
        
        if (opcion >= 1 && opcion <= 4) {
            int n = tamanios[opcion - 1];
            printf("\nGenerando %d puntos aleatorios...\n", n);
            
            Punto* puntos = malloc(n * sizeof(Punto));
            if (puntos == NULL) {
                printf("Error: No se pudo asignar memoria para %d puntos\n", n);
                continue;
            }
            
            generarPuntosAleatorios(puntos, n);
            
            Punto par1, par2;
            double distancia_min;
            
            // Medir tiempo de ejecución
            clock_t inicio = clock();
            
            if (n <= 1000) {
                distancia_min = encontrarParMasCercano(puntos, n, &par1, &par2);
            } else {
                // Para 100000 puntos, mostrar mensaje ya que puede tomar tiempo
                printf("Calculando para 100000 puntos (puede tomar unos segundos)...\n");
                distancia_min = encontrarParMasCercano(puntos, n, &par1, &par2);
            }
            
            clock_t fin = clock();
            double tiempo_ejecucion = ((double)(fin - inicio)) / CLOCKS_PER_SEC;
            
            // Mostrar resultados
            printf("\n--- RESULTADOS para %d puntos ---\n", n);
            printf("Par mas cercano:\n");
            printf("Punto 1: (%.2f, %.2f)\n", par1.x, par1.y);
            printf("Punto 2: (%.2f, %.2f)\n", par2.x, par2.y);
            printf("Distancia minima: %.6f\n", distancia_min);
            printf("Tiempo de ejecucion: %.6f segundos\n", tiempo_ejecucion);
            
            free(puntos);
            
        } else if (opcion != 5) {
            printf("Opcion no valida. Intente nuevamente.\n");
        }
        
    } while (opcion != 5);
    
    printf("Hasta luego!\n");
    return 0;
}