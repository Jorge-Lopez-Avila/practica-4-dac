import math
import random
import time
import sys

class Punto:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    
    def __str__(self):
        return f"({self.x:.2f}, {self.y:.2f})"

def distancia(p1, p2):
    """Calcula la distancia euclidiana entre dos puntos"""
    return math.sqrt((p1.x - p2.x)**2 + (p1.y - p2.y)**2)

def fuerza_bruta(puntos):
    """Encuentra el par más cercano usando fuerza bruta (para n <= 3)"""
    n = len(puntos)
    min_dist = float('inf')
    par1, par2 = puntos[0], puntos[1]
    
    for i in range(n):
        for j in range(i + 1, n):
            dist = distancia(puntos[i], puntos[j])
            if dist < min_dist:
                min_dist = dist
                par1, par2 = puntos[i], puntos[j]
    
    return min_dist, par1, par2

def franja_mas_cercana(franja, dist_min):
    """Encuentra el par más cercano en la franja central"""
    # Ordenar por coordenada Y
    franja_ordenada = sorted(franja, key=lambda p: p.y)
    n = len(franja_ordenada)
    min_dist = dist_min
    par1, par2 = franja_ordenada[0], franja_ordenada[1]
    
    for i in range(n):
        for j in range(i + 1, n):
            # Optimización: solo comparar si diferencia en Y es menor que dist_min
            if franja_ordenada[j].y - franja_ordenada[i].y >= min_dist:
                break
            dist = distancia(franja_ordenada[i], franja_ordenada[j])
            if dist < min_dist:
                min_dist = dist
                par1, par2 = franja_ordenada[i], franja_ordenada[j]
    
    return min_dist, par1, par2

def par_mas_cercano_dyc(puntos_x, puntos_y):
    """Algoritmo principal Divide y Vencerás para encontrar el par más cercano"""
    n = len(puntos_x)
    
    # Caso base: usar fuerza bruta para pocos puntos
    if n <= 3:
        return fuerza_bruta(puntos_x)
    
    # Dividir el conjunto en dos mitades
    mid = n // 2
    punto_medio = puntos_x[mid]
    
    # Dividir puntos_y en mitades izquierda y derecha
    puntos_y_izq = []
    puntos_y_der = []
    
    for punto in puntos_y:
        if punto.x <= punto_medio.x and len(puntos_y_izq) < mid:
            puntos_y_izq.append(punto)
        else:
            puntos_y_der.append(punto)
    
    # Resolver recursivamente para ambas mitades
    dist_izq, par1_izq, par2_izq = par_mas_cercano_dyc(puntos_x[:mid], puntos_y_izq)
    dist_der, par1_der, par2_der = par_mas_cercano_dyc(puntos_x[mid:], puntos_y_der)
    
    # Encontrar la distancia mínima entre las dos mitades
    if dist_izq < dist_der:
        dist_min = dist_izq
        mejor_par1, mejor_par2 = par1_izq, par2_izq
    else:
        dist_min = dist_der
        mejor_par1, mejor_par2 = par1_der, par2_der
    
    # Construir la franja central
    franja = []
    for punto in puntos_y:
        if abs(punto.x - punto_medio.x) < dist_min:
            franja.append(punto)
    
    # Verificar pares en la franja central
    if len(franja) > 1:
        dist_franja, par1_franja, par2_franja = franja_mas_cercana(franja, dist_min)
        if dist_franja < dist_min:
            dist_min = dist_franja
            mejor_par1, mejor_par2 = par1_franja, par2_franja
    
    return dist_min, mejor_par1, mejor_par2

def encontrar_par_mas_cercano(puntos):
    """Función wrapper que prepara los datos para el algoritmo principal"""
    # Crear copias ordenadas por X e Y
    puntos_x = sorted(puntos, key=lambda p: p.x)
    puntos_y = sorted(puntos, key=lambda p: p.y)
    
    return par_mas_cercano_dyc(puntos_x, puntos_y)

def generar_puntos_aleatorios(n):
    """Genera n puntos aleatorios en el rango [0, 1000] x [0, 1000]"""
    puntos = []
    for _ in range(n):
        x = random.uniform(0, 1000)
        y = random.uniform(0, 1000)
        puntos.append(Punto(x, y))
    return puntos

def mostrar_menu():
    """Muestra el menú de opciones"""
    print("\n=== PAR DE PUNTOS MÁS CERCANOS (Divide y Vencerás) ===")
    print("1. Probar con 10 puntos")
    print("2. Probar con 100 puntos")
    print("3. Probar con 1000 puntos")
    print("4. Probar con 10000 puntos")
    print("5. Salir")
    return input("Seleccione una opción: ")

def main():
    """Función principal del programa"""
    random.seed(time.time())
    
    print("ALGORITMO DE PAR DE PUNTOS MÁS CERCANOS")
    print("Usando el paradigma Divide y Vencerás")
    
    while True:
        try:
            opcion = mostrar_menu()
            
            if opcion == '5':
                print("¡Hasta luego!")
                break
            
            tamanios = {'1': 10, '2': 100, '3': 1000, '4': 10000}
            
            if opcion in tamanios:
                n = tamanios[opcion]
                print(f"\nGenerando {n} puntos aleatorios...")
                
                puntos = generar_puntos_aleatorios(n)
                
                # Medir tiempo de ejecución
                inicio = time.time()
                distancia_min, par1, par2 = encontrar_par_mas_cercano(puntos)
                fin = time.time()
                
                tiempo_ejecucion = fin - inicio
                
                # Mostrar resultados
                print(f"\n--- RESULTADOS para {n} puntos ---")
                print(f"Par más cercano:")
                print(f"Punto 1: {par1}")
                print(f"Punto 2: {par2}")
                print(f"Distancia mínima: {distancia_min:.6f}")
                print(f"Tiempo de ejecución: {tiempo_ejecucion:.6f} segundos")
                
                # Para tiempos muy pequeños, mostrar en microsegundos
                if tiempo_ejecucion < 0.001:
                    print(f"Tiempo en microsegundos: {tiempo_ejecucion * 1000000:.2f} μs")
                elif tiempo_ejecucion < 1:
                    print(f"Tiempo en milisegundos: {tiempo_ejecucion * 1000:.2f} ms")
                    
            else:
                print("Opción no válida. Por favor, seleccione 1-5.")
                
        except KeyboardInterrupt:
            print("\n\nPrograma interrumpido por el usuario.")
            break
        except Exception as e:
            print(f"\nError: {e}")
            print("Por favor, intente nuevamente.")

# Función adicional para pruebas con datos específicos
def prueba_con_datos_especificos():
    """Función para probar con datos de ejemplo conocidos"""
    print("\n--- PRUEBA CON DATOS ESPECÍFICOS ---")
    
    # Datos de prueba donde sabemos cuál debería ser el resultado
    puntos_prueba = [
        Punto(1, 2),   # A
        Punto(4, 6),   # B
        Punto(7, 3),   # C
        Punto(9, 1),   # D
        Punto(2, 8),   # E
        Punto(5, 4)    # F
    ]
    
    print("Puntos de prueba:")
    for i, punto in enumerate(puntos_prueba):
        print(f"  P{i+1}: {punto}")
    
    distancia_min, par1, par2 = encontrar_par_mas_cercano(puntos_prueba)
    
    print(f"\nResultado:")
    print(f"Par más cercano: {par1} y {par2}")
    print(f"Distancia: {distancia_min:.6f}")
    print(f"Distancia esperada entre C(7,3) y F(5,4): {math.sqrt(5):.6f}")

if __name__ == "__main__":
    # Ejecutar prueba con datos específicos primero
    prueba_con_datos_especificos()
    
    # Ejecutar el programa principal
    main()