"""Ejemplo 21. Árbol de recubrimiento mínimo con Kruskal y Union-Find."""


class Conjuntos:
    def __init__(self, n: int):
        self.padre = list(range(n))
        self.tam = [1] * n

    def buscar(self, x: int) -> int:
        padre = self.padre
        while padre[x] != x:
            padre[x] = padre[padre[x]]      # compresión a la mitad
            x = padre[x]
        return x

    def unir(self, a: int, b: int) -> bool:
        a, b = self.buscar(a), self.buscar(b)
        if a == b:
            return False                    # la arista cerraría un ciclo
        if self.tam[a] < self.tam[b]:
            a, b = b, a
        self.padre[b] = a
        self.tam[a] += self.tam[b]
        return True


def main() -> None:
    nombres = "ABCDEFG"
    # Cada arista es (peso, u, v): así el orden natural es por peso.
    aristas = [(4, 0, 1), (3, 0, 2), (5, 1, 2), (6, 1, 3), (8, 2, 3), (7, 2, 4),
               (2, 3, 4), (9, 3, 5), (10, 4, 5), (12, 4, 6), (1, 5, 6)]
    n = len(nombres)
    conjuntos = Conjuntos(n)
    arbol = []
    for peso, u, v in sorted(aristas):
        if len(arbol) == n - 1:
            break
        aceptada = conjuntos.unir(u, v)
        if aceptada:
            arbol.append((peso, u, v))
        estado = "aceptada" if aceptada else "rechazada, cierra un ciclo"
        print(f"{nombres[u]}-{nombres[v]} ({peso:2d}): {estado}")
    if len(arbol) == n - 1:
        print("Peso del arbol minimo:", sum(peso for peso, _, _ in arbol))
    else:
        print("El grafo no es conexo")


if __name__ == "__main__":
    main()
