import random
import time

def quick_select(arr, k):
    if len(arr) == 1:
        return arr[0]
    pivote = random.choice(arr)
    menores = [x for x in arr if x < pivote]
    iguales = [x for x in arr if x == pivote]
    mayores = [x for x in arr if x > pivote]

    if k <= len(menores):
        return quick_select(menores, k)
    elif k <= len(menores) + len(iguales):
        return pivote
    else:
        return quick_select(mayores, k - len(menores) - len(iguales))

print("Quick Select")
n = int(input("Tamaño del arreglo: "))
k = int(input("Valor de k: "))

arr = [random.randint(1, 1000000) for _ in range(n)]

inicio = time.perf_counter()
resultado = quick_select(arr, k)
fin = time.perf_counter()

print("El", k, "elemento más pequeño es:", resultado)
print("Tiempo de ejecución:", fin - inicio, "segundos")
