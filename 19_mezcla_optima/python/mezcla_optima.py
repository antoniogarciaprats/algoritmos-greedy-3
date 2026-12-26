"""Ejemplo 19. Orden óptimo para mezclar ficheros ordenados de dos en dos."""
import heapq
from itertools import accumulate


def main() -> None:
    registros = [35, 12, 50, 8, 20, 15]     # en miles

    # Mezcla secuencial: el resultado se combina con el fichero siguiente.
    secuencial = sum(list(accumulate(registros))[1:])
    print(f"Mezcla secuencial: {secuencial} mil registros movidos")

    # Mezcla voraz: siempre los dos ficheros más pequeños.
    cola = list(registros)
    heapq.heapify(cola)
    coste = 0
    while len(cola) > 1:
        a = heapq.heappop(cola)
        b = heapq.heappop(cola)
        coste += a + b
        print(f"  {a} + {b} = {a + b} (acumulado {coste})")
        heapq.heappush(cola, a + b)
    print(f"Mezcla voraz     : {coste} mil registros movidos")


if __name__ == "__main__":
    main()
