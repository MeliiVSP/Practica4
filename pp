import random
import math
import time

def dist(p1, p2):
    return math.sqrt((p1[0]-p2[0])**2 + (p1[1]-p2[1])**2)

def brute_force(puntos):
    min_d = float('inf')
    par = None
    for i in range(len(puntos)):
        for j in range(i+1, len(puntos)):
            d = dist(puntos[i], puntos[j])
            if d < min_d:
                min_d = d
                par = (puntos[i], puntos[j])
    return par, min_d

def strip_closest(strip, dmin):
    min_d = dmin
    par = None
    strip.sort(key=lambda p: p[1])
    for i in range(len(strip)):
        for j in range(i+1, len(strip)):
            if (strip[j][1] - strip[i][1]) >= min_d:
                break
            d = dist(strip[i], strip[j])
            if d < min_d:
                min_d = d
                par = (strip[i], strip[j])
    return par, min_d

def closest_pair(puntos):
    if len(puntos) <= 3:
        return brute_force(puntos)
    mid = len(puntos)//2
    midp = puntos[mid]
    par1, d1 = closest_pair(puntos[:mid])
    par2, d2 = closest_pair(puntos[mid:])
    if d1 < d2:
        dmin = d1
        par_min = par1
    else:
        dmin = d2
        par_min = par2
    strip = [p for p in puntos if abs(p[0] - midp[0]) < dmin]
    par3, d3 = strip_closest(strip, dmin)
    if d3 < dmin:
        return par3, d3
    else:
        return par_min, dmin

print("Par de puntos más cercanos")
n = int(input("Número de puntos: "))
puntos = [(random.uniform(0, 1000), random.uniform(0, 1000)) for _ in range(n)]

inicio = time.perf_counter()
puntos.sort(key=lambda p: p[0])
res, d = closest_pair(puntos)
fin = time.perf_counter()

print("Puntos más cercanos:", res)
print("Distancia mínima:", d)
print("Tiempo de ejecución:", fin - inicio, "segundos")

