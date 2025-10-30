import time
import random
import sys

def partition(arr, low, high):
    """
    Función de partición que reorganiza el arreglo alrededor de un pivote
    """
    pivot = arr[high]  # Elegimos el último elemento como pivote
    i = low - 1  # Índice del elemento más pequeño
    
    # Recorremos desde low hasta high-1
    for j in range(low, high):
        if arr[j] <= pivot:
            i += 1
            # Intercambiamos elementos
            arr[i], arr[j] = arr[j], arr[i]
    
    # Colocamos el pivote en su posición correcta
    arr[i + 1], arr[high] = arr[high], arr[i + 1]
    return i + 1

def quick_select(arr, low, high, k):
    """
    Implementación de QuickSelect usando el paradigma Divide y Vencerás
    """
    if low <= high:
        # DIVIDIR: Particionar el arreglo
        pi = partition(arr, low, high)
        
        # CONQUISTAR: Decidir en qué mitad buscar
        if pi == k - 1:
            # Encontramos el elemento
            return arr[pi]
        elif pi > k - 1:
            # Buscar en la parte izquierda
            return quick_select(arr, low, pi - 1, k)
        else:
            # Buscar en la parte derecha
            return quick_select(arr, pi + 1, high, k)
    
    return -1  # k está fuera de rango

def generar_arreglo_aleatorio(n):
    """
    Genera un arreglo de n elementos con valores aleatorios
    """
    return [random.randint(0, 9999) for _ in range(n)]

def medir_tiempo_quick_select(arr, k, iteraciones=1000):
    """
    Mide el tiempo de ejecución de QuickSelect con precisión
    """
    # Para arreglos pequeños, ejecutar múltiples veces y promediar
    inicio = time.time()
    
    for _ in range(iteraciones):
        copia = arr.copy()  # Crear copia para no modificar el original
        resultado = quick_select(copia, 0, len(copia) - 1, k)
    
    fin = time.time()
    tiempo_total = fin - inicio
    return resultado, tiempo_total / iteraciones  # Tiempo promedio

def mostrar_menu():
    """
    Muestra el menú de opciones al usuario
    """
    print("\n" + "="*50)
    print("       QUICK SELECT - k-ésimo elemento más pequeño")
    print("="*50)
    print("1. Probar con 100 elementos")
    print("2. Probar con 1,000 elementos")
    print("3. Probar con 100,000 elementos")
    print("4. Salir")
    print("-"*50)

def main():
    """
    Función principal del programa
    """
    random.seed()  # Inicializar generador de números aleatorios
    
    print("NOTA: Los tiempos para arreglos pequeños se miden ejecutando")
    print("el algoritmo 1000 veces y promediando los resultados.")
    
    while True:
        mostrar_menu()
        
        try:
            opcion = int(input("Seleccione una opción: "))
        except ValueError:
            print("Error: Por favor ingrese un número válido.")
            continue
        
        if opcion in [1, 2, 3]:
            try:
                k = int(input("Ingrese el valor de k: "))
                if k <= 0:
                    print("Error: k debe ser mayor que 0")
                    continue
            except ValueError:
                print("Error: Por favor ingrese un número válido para k.")
                continue
        
        # Procesar la opción seleccionada
        if opcion == 1:
            # 100 elementos
            n = 100
            arr_original = generar_arreglo_aleatorio(n)
            
            resultado, tiempo_promedio = medir_tiempo_quick_select(arr_original, k)
            
            print(f"\n--- Resultados para {n} elementos ---")
            if resultado != -1:
                print(f"El {k}-ésimo elemento más pequeño es: {resultado}")
            else:
                print("Error: k está fuera de rango")
            print(f"Tiempo de ejecución promedio: {tiempo_promedio:.8f} segundos")
            print(f"Tiempo en microsegundos: {tiempo_promedio * 1000000:.2f} μs")
        
        elif opcion == 2:
            # 1,000 elementos
            n = 1000
            arr_original = generar_arreglo_aleatorio(n)
            
            resultado, tiempo_promedio = medir_tiempo_quick_select(arr_original, k)
            
            print(f"\n--- Resultados para {n} elementos ---")
            if resultado != -1:
                print(f"El {k}-ésimo elemento más pequeño es: {resultado}")
            else:
                print("Error: k está fuera de rango")
            print(f"Tiempo de ejecución promedio: {tiempo_promedio:.8f} segundos")
            print(f"Tiempo en microsegundos: {tiempo_promedio * 1000000:.2f} μs")
        
        elif opcion == 3:
            # 100,000 elementos - estrategia diferente
            n = 100000
            arr_original = generar_arreglo_aleatorio(n)
            
            # Para arreglos grandes, una sola ejecución es suficiente
            copia = arr_original.copy()
            
            inicio = time.time()
            resultado = quick_select(copia, 0, len(copia) - 1, k)
            fin = time.time()
            
            tiempo_ejecucion = fin - inicio
            
            print(f"\n--- Resultados para {n} elementos ---")
            if resultado != -1:
                print(f"El {k}-ésimo elemento más pequeño es: {resultado}")
            else:
                print("Error: k está fuera de rango")
            print(f"Tiempo de ejecución: {tiempo_ejecucion:.6f} segundos")
            print(f"Tiempo en milisegundos: {tiempo_ejecucion * 1000:.2f} ms")
        
        elif opcion == 4:
            print("¡Hasta luego!")
            break
        
        else:
            print("Opción no válida. Por favor, seleccione una opción entre 1 y 4.")

if __name__ == "__main__":
    main()