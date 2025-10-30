import random
import time

def merge_and_count(arr, temp, left, mid, right):
    """
    Fusiona dos subarreglos ordenados y cuenta las inversiones entre ellos
    """
    i = left      # Índice para subarreglo izquierdo
    j = mid + 1   # Índice para subarreglo derecho  
    k = left      # Índice para arreglo temporal
    inv_count = 0
    
    # Fusionar mientras haya elementos en ambos subarreglos
    while i <= mid and j <= right:
        if arr[i] <= arr[j]:
            temp[k] = arr[i]
            i += 1
        else:
            temp[k] = arr[j]
            j += 1
            # Todos los elementos restantes en izquierda son mayores que arr[j]
            inv_count += (mid - i + 1)
        k += 1
    
    # Copiar elementos restantes del subarreglo izquierdo
    while i <= mid:
        temp[k] = arr[i]
        i += 1
        k += 1
    
    # Copiar elementos restantes del subarreglo derecho
    while j <= right:
        temp[k] = arr[j]
        j += 1
        k += 1
    
    # Copiar el arreglo temporal de vuelta al original
    for idx in range(left, right + 1):
        arr[idx] = temp[idx]
    
    return inv_count

def count_inversions_dac(arr, temp, left, right):
    """
    Función principal de Divide y Vencerás para contar inversiones
    """
    inv_count = 0
    
    if left < right:
        mid = (left + right) // 2
        
        # Contar inversiones en subarreglo izquierdo
        inv_count += count_inversions_dac(arr, temp, left, mid)
        
        # Contar inversiones en subarreglo derecho
        inv_count += count_inversions_dac(arr, temp, mid + 1, right)
        
        # Contar inversiones durante la fusión
        inv_count += merge_and_count(arr, temp, left, mid, right)
    
    return inv_count

def count_inversions(arr):
    """
    Función wrapper para contar inversiones
    """
    # Crear copia para no modificar el arreglo original
    arr_copy = arr.copy()
    temp = [0] * len(arr_copy)
    
    return count_inversions_dac(arr_copy, temp, 0, len(arr_copy) - 1)

def generate_random_array(n):
    """
    Genera un arreglo de n elementos con números aleatorios
    """
    return [random.randint(0, 999) for _ in range(n)]

def main():
    """
    Función principal con menú interactivo
    """
    random.seed(time.time())
    
    print("=== CONTADOR DE INVERSIONES ===")
    print("Inversion: par i<j donde arr[i] > arr[j]\n")
    
    while True:
        print("Seleccione el tamaño del arreglo:")
        print("1. 100 elementos")
        print("2. 1000 elementos") 
        print("3. 100000 elementos")
        print("4. Salir")
        
        try:
            opcion = int(input("Opción: "))
        except ValueError:
            print("Opción no válida. Intente de nuevo.\n")
            continue
        
        if opcion == 4:
            print("Programa terminado.")
            break
        elif opcion not in [1, 2, 3]:
            print("Opción no válida. Intente de nuevo.\n")
            continue
        
        # Determinar tamaño según opción
        if opcion == 1:
            n = 100
        elif opcion == 2:
            n = 1000
        else:  # opcion == 3
            n = 100000
        
        print(f"\nGenerando arreglo de {n} elementos aleatorios...")
        arr = generate_random_array(n)
        
        print("Contando inversiones...")
        start_time = time.time()
        inversions = count_inversions(arr)
        end_time = time.time()
        
        time_taken = end_time - start_time
        
        print("\nRESULTADOS:")
        print(f"- Elementos: {n}")
        print(f"- Inversiones encontradas: {inversions}")
        print(f"- Tiempo de ejecución: {time_taken:.6f} segundos")
        print(f"- Tiempo de ejecución: {time_taken * 1000:.3f} milisegundos\n")

if __name__ == "__main__":
    main()